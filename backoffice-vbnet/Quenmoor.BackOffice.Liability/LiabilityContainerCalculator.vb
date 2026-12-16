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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Liability container record as stored by the back office.</summary>
    Public Class LiabilityContainerCalculatorRow
        Public Property ContainerNo As String
        Public Property LiabilityRef As String
        Public Property InsuredName As String
        Public Property LienFlag As Boolean
        Public Property Remarks As String
        Public Property PerilCode As String
        Public Property SettlementDate As Date
        Public Property CurrencyCode As String
        Public Property VoyageRef As String
        Public Property EffectiveDate As Date
        Public Property StatusCode As String
        Public Property ExpiryDate As Date
        Public Property ApprovedFlag As Boolean

    End Class

    ''' <summary>
    ''' Liability container reverses for sanction screening.
    ''' </summary>
    Public Class LiabilityContainerCalculator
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
        ''' Liability container reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContainerNo(ByVal rec As LiabilityContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContainerNo) Then
                problems.Add("Container no is required")
            ElseIf rec.ContainerNo.Length > 12 Then
                problems.Add("Container no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability container recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability container recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As LiabilityContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability container approves for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As LiabilityContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability container approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As LiabilityContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability container screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As LiabilityContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability container reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As LiabilityContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1990, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability container reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As LiabilityContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability container allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As LiabilityContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability container extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As LiabilityContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2004, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability container archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As LiabilityContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability container archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As LiabilityContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1995, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability container posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As LiabilityContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability container loads so finance can reconcile.
        ''' </summary>
        Public Function FindLiabilityContainerByStatus(ByVal settlementDate As Date) As List(Of LiabilityContainerCalculatorRow)
            Dim result As New List(Of LiabilityContainerCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, LIABILITY_REF, INSURED_NAME, LIEN_FLAG, REMARKS FROM dbo.LIABILITY_CONTAINER WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityContainerCalculatorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability container screens for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability container approves for the monthly bordereau.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability container enriches before it reaches the ledger.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability container allocates once the treaty year rolls over.
        ''' </summary>
        Public Function FindLiabilityContainerByStatus2(ByVal containerNo As String) As List(Of LiabilityContainerCalculatorRow)
            Dim result As New List(Of LiabilityContainerCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, LIABILITY_REF, INSURED_NAME, LIEN_FLAG, REMARKS FROM dbo.LIABILITY_CONTAINER WHERE CONTAINER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityContainerCalculatorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability container reports on for the monthly bordereau.
        ''' </summary>
        Public Function CalculateCommission2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability container screens so finance can reconcile.
        ''' </summary>
        Public Function FindLiabilityContainerByPeriod(ByVal currencyCode As String) As List(Of LiabilityContainerCalculatorRow)
            Dim result As New List(Of LiabilityContainerCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, LIABILITY_REF, INSURED_NAME, LIEN_FLAG, REMARKS FROM dbo.LIABILITY_CONTAINER WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityContainerCalculatorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability container posts for the monthly bordereau.
        ''' </summary>
        Public Function FindLiabilityContainerOpen(ByVal lienFlag As Boolean) As List(Of LiabilityContainerCalculatorRow)
            Dim result As New List(Of LiabilityContainerCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, LIABILITY_REF, INSURED_NAME, LIEN_FLAG, REMARKS FROM dbo.LIABILITY_CONTAINER WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityContainerCalculatorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability container extracts once the treaty year rolls over.
        ''' </summary>
        Public Function FindLiabilityContainerOpen2(ByVal effectiveDate As Date) As List(Of LiabilityContainerCalculatorRow)
            Dim result As New List(Of LiabilityContainerCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, LIABILITY_REF, INSURED_NAME, LIEN_FLAG, REMARKS FROM dbo.LIABILITY_CONTAINER WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityContainerCalculatorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
