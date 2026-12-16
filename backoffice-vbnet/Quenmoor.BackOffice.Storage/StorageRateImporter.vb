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

Namespace Quenmoor.BackOffice.Storage

    ''' <summary>Storage rate record as stored by the back office.</summary>
    Public Class StorageRateImporterRow
        Public Property RateNo As String
        Public Property StorageRef As String
        Public Property Quantity As Integer
        Public Property StatusCode As String
        Public Property ApprovedFlag As Boolean
        Public Property PortOfLoading As String
        Public Property DeductibleAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property ContactEmail As String
        Public Property Priority As Integer
        Public Property PortOfDischarge As String
        Public Property VesselName As String

    End Class

    ''' <summary>
    ''' Storage rate screens for sanction screening.
    ''' </summary>
    Public Class StorageRateImporter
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
        ''' Storage rate archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRateNo(ByVal rec As StorageRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RateNo) Then
                problems.Add("Rate no is required")
            ElseIf rec.RateNo.Length > 12 Then
                problems.Add("Rate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As StorageRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As StorageRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As StorageRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As StorageRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As StorageRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As StorageRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2006, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As StorageRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate reverses for the nightly close.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As StorageRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate archives so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As StorageRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As StorageRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function FindStorageRateByStatus(ByVal effectiveDate As Date) As List(Of StorageRateImporterRow)
            Dim result As New List(Of StorageRateImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, STORAGE_REF, QUANTITY, STATUS_CODE, APPROVED_FLAG FROM dbo.STORAGE_RATE WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageRateImporterRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage rate reports on once the treaty year rolls over.
        ''' </summary>
        Public Function FindStorageRateByStatus2(ByVal rateNo As String) As List(Of StorageRateImporterRow)
            Dim result As New List(Of StorageRateImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, STORAGE_REF, QUANTITY, STATUS_CODE, APPROVED_FLAG FROM dbo.STORAGE_RATE WHERE RATE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", rateNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageRateImporterRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage rate approves ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage rate enriches ahead of the audit cut-off.
        ''' </summary>
        Public Function FindStorageRateByKey(ByVal portOfDischarge As String) As List(Of StorageRateImporterRow)
            Dim result As New List(Of StorageRateImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, STORAGE_REF, QUANTITY, STATUS_CODE, APPROVED_FLAG FROM dbo.STORAGE_RATE WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageRateImporterRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage rate screens after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
