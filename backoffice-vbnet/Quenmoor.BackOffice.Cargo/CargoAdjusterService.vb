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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo adjuster record as stored by the back office.</summary>
    Public Class CargoAdjusterServiceRow
        Public Property AdjusterNo As String
        Public Property CargoRef As String
        Public Property Quantity As Integer
        Public Property ContactEmail As String
        Public Property CancelledFlag As Boolean
        Public Property LienFlag As Boolean
        Public Property TaxAmount As Decimal
        Public Property Remarks As String
        Public Property CreatedTs As DateTime

    End Class

    ''' <summary>
    ''' Cargo adjuster loads ahead of the audit cut-off.
    ''' </summary>
    Public Class CargoAdjusterService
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
        ''' Cargo adjuster flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateAdjusterNo(ByVal rec As CargoAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AdjusterNo) Then
                problems.Add("Adjuster no is required")
            ElseIf rec.AdjusterNo.Length > 12 Then
                problems.Add("Adjuster no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo adjuster screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo adjuster validates for the nightly close.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As CargoAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo adjuster approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As CargoAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo adjuster enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As CargoAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo adjuster loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As CargoAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo adjuster posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As CargoAdjusterServiceRow) As List(Of String)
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
        ''' Cargo adjuster flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As CargoAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo adjuster reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As CargoAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2007, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo adjuster re-rates for sanction screening.
        ''' </summary>
        Public Function FindCargoAdjusterByBroker(ByVal lienFlag As Boolean) As List(Of CargoAdjusterServiceRow)
            Dim result As New List(Of CargoAdjusterServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM dbo.CARGO_ADJUSTER WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoAdjusterServiceRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo adjuster screens before it reaches the ledger.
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
        ''' Cargo adjuster reverses before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoAdjusterOpen(ByVal taxAmount As Decimal) As List(Of CargoAdjusterServiceRow)
            Dim result As New List(Of CargoAdjusterServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM dbo.CARGO_ADJUSTER WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoAdjusterServiceRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo adjuster reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindCargoAdjusterByPeriod(ByVal quantity As Integer) As List(Of CargoAdjusterServiceRow)
            Dim result As New List(Of CargoAdjusterServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM dbo.CARGO_ADJUSTER WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoAdjusterServiceRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo adjuster approves for the nightly close.
        ''' </summary>
        Public Function FindCargoAdjusterOpen2(ByVal adjusterNo As String) As List(Of CargoAdjusterServiceRow)
            Dim result As New List(Of CargoAdjusterServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM dbo.CARGO_ADJUSTER WHERE ADJUSTER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", adjusterNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoAdjusterServiceRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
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
