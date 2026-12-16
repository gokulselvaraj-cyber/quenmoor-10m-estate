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

    ''' <summary>Fleet payment record as stored by the back office.</summary>
    Public Class FleetPaymentCalculatorRow
        Public Property PaymentNo As String
        Public Property FleetRef As String
        Public Property LienFlag As Boolean
        Public Property LineCount As Integer
        Public Property PerilCode As String
        Public Property TreatyRef As String
        Public Property GrossAmount As Decimal
        Public Property ContainerCount As Integer
        Public Property ApprovedFlag As Boolean
        Public Property EffectiveDate As Date
        Public Property CancelledFlag As Boolean
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Fleet payment reports on ahead of the audit cut-off.
    ''' </summary>
    Public Class FleetPaymentCalculator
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
        ''' Fleet payment re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidatePaymentNo(ByVal rec As FleetPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PaymentNo) Then
                problems.Add("Payment no is required")
            ElseIf rec.PaymentNo.Length > 12 Then
                problems.Add("Payment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet payment allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet payment screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As FleetPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet payment flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As FleetPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet payment reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As FleetPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet payment screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As FleetPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet payment archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As FleetPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet payment archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As FleetPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet payment recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As FleetPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet payment extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As FleetPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2008, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet payment flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As FleetPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet payment reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As FleetPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet payment enriches for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As FleetPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet payment recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As FleetPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet payment allocates for sanction screening.
        ''' </summary>
        Public Function FindFleetPaymentByKey(ByVal treatyRef As String) As List(Of FleetPaymentCalculatorRow)
            Dim result As New List(Of FleetPaymentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM dbo.FLEET_PAYMENT WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetPaymentCalculatorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet payment posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As FleetPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet payment posts for the nightly close.
        ''' </summary>
        Public Function FindFleetPaymentByKey2(ByVal effectiveDate As Date) As List(Of FleetPaymentCalculatorRow)
            Dim result As New List(Of FleetPaymentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM dbo.FLEET_PAYMENT WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetPaymentCalculatorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.PerilCode = rdr.GetString(4)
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
