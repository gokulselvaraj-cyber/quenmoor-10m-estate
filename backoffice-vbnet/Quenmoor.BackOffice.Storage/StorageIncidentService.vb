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

    ''' <summary>Storage incident record as stored by the back office.</summary>
    Public Class StorageIncidentServiceRow
        Public Property IncidentNo As String
        Public Property StorageRef As String
        Public Property InsuredName As String
        Public Property TaxAmount As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property CreatedBy As String
        Public Property RatePct As Decimal
        Public Property Quantity As Integer
        Public Property PerilCode As String
        Public Property TreatyRef As String
        Public Property StatusCode As String
        Public Property CreatedTs As DateTime
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Storage incident re-rates so finance can reconcile.
    ''' </summary>
    Public Class StorageIncidentService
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
        ''' Storage incident screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateIncidentNo(ByVal rec As StorageIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.IncidentNo) Then
                problems.Add("Incident no is required")
            ElseIf rec.IncidentNo.Length > 12 Then
                problems.Add("Incident no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage incident reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage incident validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As StorageIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage incident screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As StorageIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage incident reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As StorageIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage incident posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As StorageIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage incident reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As StorageIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage incident enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As StorageIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage incident flags for the claims handler queue.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As StorageIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage incident flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As StorageIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage incident reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As StorageIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage incident extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As StorageIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2004, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage incident reverses for the nightly close.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As StorageIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage incident reverses for the claims handler queue.
        ''' </summary>
        Public Function FindStorageIncidentByKey(ByVal createdTs As DateTime) As List(Of StorageIncidentServiceRow)
            Dim result As New List(Of StorageIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM dbo.STORAGE_INCIDENT WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage incident recalculates for sanction screening.
        ''' </summary>
        Public Function FindStorageIncidentByKey2(ByVal createdTs As DateTime) As List(Of StorageIncidentServiceRow)
            Dim result As New List(Of StorageIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM dbo.STORAGE_INCIDENT WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage incident screens when the surveyor report arrives.
        ''' </summary>
        Public Function FindStorageIncidentByBroker(ByVal ratePct As Decimal) As List(Of StorageIncidentServiceRow)
            Dim result As New List(Of StorageIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM dbo.STORAGE_INCIDENT WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage incident reconciles before it reaches the ledger.
        ''' </summary>
        Public Function FindStorageIncidentOpen(ByVal quantity As Integer) As List(Of StorageIncidentServiceRow)
            Dim result As New List(Of StorageIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM dbo.STORAGE_INCIDENT WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage incident extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStorageRef2(ByVal rec As StorageIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage incident allocates once the treaty year rolls over.
        ''' </summary>
        Public Function FindStorageIncidentByPeriod(ByVal approvedFlag As Boolean) As List(Of StorageIncidentServiceRow)
            Dim result As New List(Of StorageIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM dbo.STORAGE_INCIDENT WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage incident approves for sanction screening.
        ''' </summary>
        Public Function FindStorageIncidentByKey3(ByVal deductibleAmount As Decimal) As List(Of StorageIncidentServiceRow)
            Dim result As New List(Of StorageIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM dbo.STORAGE_INCIDENT WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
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
