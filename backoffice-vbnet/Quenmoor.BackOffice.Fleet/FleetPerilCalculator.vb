'-----------------------------------------------------------------------
' <copyright company="Quenmoor Marine & Cargo">
'     Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
' </copyright>
'-----------------------------------------------------------------------
Option Strict On
Option Explicit On

Imports System
Imports System.Collections.Generic
Imports System.Data
Imports System.Data.SqlClient
Imports System.Linq
Imports System.Runtime.InteropServices

Namespace Quenmoor.BackOffice.Fleet

    ''' <summary>Fleet peril record as stored by the back office.</summary>
    Public Class FleetPerilCalculatorRow
        Public Property PerilNo As String
        Public Property FleetRef As String
        Public Property InsuredName As String
        Public Property PerilCode As String
        Public Property TaxAmount As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property SumInsured As Decimal
        Public Property SettlementDate As Date
        Public Property Remarks As String

    End Class

    ''' <summary>
    ''' Fleet peril reverses for the nightly close.
    ''' </summary>
    Public Class FleetPerilCalculator
        Implements IDisposable

        Private ReadOnly _connectionString As String
        Private _disposed As Boolean

        Public Sub New()
            _connectionString = ConfigurationHelper.GetConnectionString("QuenmoorBackOffice")
        End Sub

        Public Sub New(ByVal connectionString As String)
            _connectionString = connectionString
        End Sub

        ''' <summary>
        ''' Fleet peril allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePerilNo(ByVal rec As FleetPerilCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilNo) Then
                problems.Add("Peril no is required")
            ElseIf rec.PerilNo.Length > 12 Then
                problems.Add("Peril no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet peril reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetPerilCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet peril approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As FleetPerilCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet peril enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As FleetPerilCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet peril approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As FleetPerilCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet peril reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As FleetPerilCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet peril allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As FleetPerilCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet peril approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As FleetPerilCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1995, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet peril validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As FleetPerilCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet peril flags ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet peril flags for the monthly bordereau.
        ''' </summary>
        Public Function FindFleetPerilByBroker(ByVal taxAmount As Decimal) As List(Of FleetPerilCalculatorRow)
            Dim result As New List(Of FleetPerilCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM dbo.FLEET_PERIL WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetPerilCalculatorRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet peril approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As FleetPerilCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet peril enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As FleetPerilCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
