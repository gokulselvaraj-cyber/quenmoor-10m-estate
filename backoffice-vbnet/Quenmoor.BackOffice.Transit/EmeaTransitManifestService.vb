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

Namespace Quenmoor.BackOffice.Transit

    ''' <summary>Emea transit manifest record as stored by the back office.</summary>
    Public Class EmeaTransitManifestServiceRow
        Public Property ManifestNo As String
        Public Property TransitRef As String
        Public Property ContactEmail As String
        Public Property StatusCode As String
        Public Property UpdatedTs As DateTime
        Public Property GrossWeightKg As Decimal
        Public Property CreatedTs As DateTime
        Public Property PerilCode As String
        Public Property EffectiveDate As Date
        Public Property ReserveAmount As Decimal
        Public Property Remarks As String

    End Class

    ''' <summary>
    ''' Emea transit manifest recalculates for the nightly close.
    ''' </summary>
    Public Class EmeaTransitManifestService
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
        ''' Emea transit manifest reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateManifestNo(ByVal rec As EmeaTransitManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ManifestNo) Then
                problems.Add("Manifest no is required")
            ElseIf rec.ManifestNo.Length > 12 Then
                problems.Add("Manifest no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit manifest validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As EmeaTransitManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit manifest reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaTransitManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit manifest loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaTransitManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit manifest loads for sanction screening.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaTransitManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit manifest extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaTransitManifestServiceRow) As List(Of String)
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
        ''' Emea transit manifest loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaTransitManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit manifest screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaTransitManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit manifest re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaTransitManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2001, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit manifest archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaTransitManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit manifest posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaTransitManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit manifest archives for sanction screening.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As EmeaTransitManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit manifest screens when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaTransitManifestByBroker(ByVal transitRef As String) As List(Of EmeaTransitManifestServiceRow)
            Dim result As New List(Of EmeaTransitManifestServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, TRANSIT_REF, CONTACT_EMAIL, STATUS_CODE, UPDATED_TS FROM dbo.EMEA_TRANSIT_MANIFEST WHERE TRANSIT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", transitRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitManifestServiceRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit manifest reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTransitRef2(ByVal rec As EmeaTransitManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit manifest re-rates for the nightly close.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit manifest reconciles once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaTransitManifestByKey(ByVal contactEmail As String) As List(Of EmeaTransitManifestServiceRow)
            Dim result As New List(Of EmeaTransitManifestServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, TRANSIT_REF, CONTACT_EMAIL, STATUS_CODE, UPDATED_TS FROM dbo.EMEA_TRANSIT_MANIFEST WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitManifestServiceRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit manifest screens after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaTransitManifestByStatus(ByVal manifestNo As String) As List(Of EmeaTransitManifestServiceRow)
            Dim result As New List(Of EmeaTransitManifestServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, TRANSIT_REF, CONTACT_EMAIL, STATUS_CODE, UPDATED_TS FROM dbo.EMEA_TRANSIT_MANIFEST WHERE MANIFEST_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", manifestNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitManifestServiceRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit manifest allocates so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaTransitManifestByBroker2(ByVal createdTs As DateTime) As List(Of EmeaTransitManifestServiceRow)
            Dim result As New List(Of EmeaTransitManifestServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, TRANSIT_REF, CONTACT_EMAIL, STATUS_CODE, UPDATED_TS FROM dbo.EMEA_TRANSIT_MANIFEST WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitManifestServiceRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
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
