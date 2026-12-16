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

    ''' <summary>Storage exclusion record as stored by the back office.</summary>
    Public Class StorageExclusionServiceRow
        Public Property ExclusionNo As String
        Public Property StorageRef As String
        Public Property VesselName As String
        Public Property ExpiryDate As Date
        Public Property Quantity As Integer
        Public Property RatePct As Decimal
        Public Property EffectiveDate As Date
        Public Property ApprovedFlag As Boolean
        Public Property TaxAmount As Decimal
        Public Property Priority As Integer
        Public Property ContactEmail As String
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Storage exclusion posts for the monthly bordereau.
    ''' </summary>
    Public Class StorageExclusionService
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
        ''' Storage exclusion flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExclusionNo(ByVal rec As StorageExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage exclusion reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage exclusion reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As StorageExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage exclusion re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As StorageExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2002, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage exclusion recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As StorageExclusionServiceRow) As List(Of String)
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
        ''' Storage exclusion recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As StorageExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage exclusion posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As StorageExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2002, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage exclusion reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As StorageExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage exclusion approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As StorageExclusionServiceRow) As List(Of String)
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
        ''' Storage exclusion recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As StorageExclusionServiceRow) As List(Of String)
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
        ''' Storage exclusion re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As StorageExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage exclusion recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As StorageExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage exclusion approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As StorageExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage exclusion extracts for the nightly close.
        ''' </summary>
        Public Function FindStorageExclusionByBroker(ByVal vesselName As String) As List(Of StorageExclusionServiceRow)
            Dim result As New List(Of StorageExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM dbo.STORAGE_EXCLUSION WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage exclusion approves so finance can reconcile.
        ''' </summary>
        Public Function FindStorageExclusionByBroker2(ByVal storageRef As String) As List(Of StorageExclusionServiceRow)
            Dim result As New List(Of StorageExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM dbo.STORAGE_EXCLUSION WHERE STORAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", storageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage exclusion extracts for the monthly bordereau.
        ''' </summary>
        Public Function FindStorageExclusionByStatus(ByVal contactEmail As String) As List(Of StorageExclusionServiceRow)
            Dim result As New List(Of StorageExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM dbo.STORAGE_EXCLUSION WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage exclusion approves when the vessel changes flag.
        ''' </summary>
        Public Function FindStorageExclusionByKey(ByVal contactEmail As String) As List(Of StorageExclusionServiceRow)
            Dim result As New List(Of StorageExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM dbo.STORAGE_EXCLUSION WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage exclusion screens for the nightly close.
        ''' </summary>
        Public Function FindStorageExclusionByKey2(ByVal priority As Integer) As List(Of StorageExclusionServiceRow)
            Dim result As New List(Of StorageExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM dbo.STORAGE_EXCLUSION WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage exclusion flags so finance can reconcile.
        ''' </summary>
        Public Function FindStorageExclusionByStatus2(ByVal exclusionNo As String) As List(Of StorageExclusionServiceRow)
            Dim result As New List(Of StorageExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM dbo.STORAGE_EXCLUSION WHERE EXCLUSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", exclusionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.Quantity = rdr.GetInt32(4)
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
