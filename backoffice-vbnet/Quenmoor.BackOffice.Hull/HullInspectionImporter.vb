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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Hull inspection record as stored by the back office.</summary>
    Public Class HullInspectionImporterRow
        Public Property InspectionNo As String
        Public Property HullRef As String
        Public Property Priority As Integer
        Public Property CreatedTs As DateTime
        Public Property ApprovedFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property GrossWeightKg As Decimal
        Public Property EffectiveDate As Date
        Public Property ExpiryDate As Date
        Public Property TaxAmount As Decimal
        Public Property Remarks As String
        Public Property StatusCode As String
        Public Property UpdatedTs As DateTime

    End Class

    ''' <summary>
    ''' Hull inspection reports on ahead of the audit cut-off.
    ''' </summary>
    Public Class HullInspectionImporter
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
        ''' Hull inspection validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInspectionNo(ByVal rec As HullInspectionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InspectionNo) Then
                problems.Add("Inspection no is required")
            ElseIf rec.InspectionNo.Length > 12 Then
                problems.Add("Inspection no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull inspection reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullInspectionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull inspection extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As HullInspectionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull inspection archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As HullInspectionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2003, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull inspection flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As HullInspectionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull inspection screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As HullInspectionImporterRow) As List(Of String)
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
        ''' Hull inspection posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As HullInspectionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull inspection reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As HullInspectionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2004, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull inspection flags for the nightly close.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As HullInspectionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2004, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull inspection validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As HullInspectionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull inspection approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As HullInspectionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull inspection archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As HullInspectionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull inspection approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As HullInspectionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull inspection screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As HullInspectionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1990, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull inspection screens ahead of the audit cut-off.
        ''' </summary>
        Public Function FindHullInspectionByKey(ByVal inspectionNo As String) As List(Of HullInspectionImporterRow)
            Dim result As New List(Of HullInspectionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM dbo.HULL_INSPECTION WHERE INSPECTION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inspectionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInspectionImporterRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull inspection reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As HullInspectionImporterRow) As List(Of String)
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
        ''' Hull inspection posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As HullInspectionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull inspection validates for the monthly bordereau.
        ''' </summary>
        Public Function FindHullInspectionByStatus(ByVal expiryDate As Date) As List(Of HullInspectionImporterRow)
            Dim result As New List(Of HullInspectionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM dbo.HULL_INSPECTION WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInspectionImporterRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull inspection recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As HullInspectionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull inspection archives when the vessel changes flag.
        ''' </summary>
        Public Function FindHullInspectionByStatus2(ByVal deductibleAmount As Decimal) As List(Of HullInspectionImporterRow)
            Dim result As New List(Of HullInspectionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM dbo.HULL_INSPECTION WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInspectionImporterRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull inspection archives for the monthly bordereau.
        ''' </summary>
        Public Function FindHullInspectionByBroker(ByVal priority As Integer) As List(Of HullInspectionImporterRow)
            Dim result As New List(Of HullInspectionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM dbo.HULL_INSPECTION WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInspectionImporterRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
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
