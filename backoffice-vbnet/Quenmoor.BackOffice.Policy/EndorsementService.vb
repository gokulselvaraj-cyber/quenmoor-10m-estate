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

Namespace Quenmoor.BackOffice.Policy

    ''' <summary>Transit endorsement record as stored by the back office.</summary>
    Public Class EndorsementServiceRow
        Public Property EndorsementNo As String
        Public Property TransitRef As String
        Public Property StatusCode As String
        Public Property ContactEmail As String
        Public Property LienFlag As Boolean
        Public Property CurrencyCode As String
        Public Property ExpiryDate As Date
        Public Property EffectiveDate As Date
        Public Property TreatyRef As String
        Public Property Quantity As Integer
        Public Property NetAmount As Decimal
        Public Property VoyageRef As String
        Public Property TaxAmount As Decimal

    End Class

    ''' <summary>
    ''' Transit endorsement approves for the claims handler queue.
    ''' </summary>
    <ComVisible(True)>
    <ProgId("Quenmoor.BackOffice.EndorsementService")>
    <ClassInterface(ClassInterfaceType.AutoDual)>
    Public Class EndorsementService
        Implements IDisposable

        Private ReadOnly _connectionString As String
        Private _disposed As Boolean

        Public Sub New()
            _connectionString = ConfigurationHelper.GetConnectionString("QuenmoorBackOffice")
        End Sub

        Public Sub New(ByVal connectionString As String)
            _connectionString = connectionString
        End Sub

        ''' <summary>Runs the stored procedure and returns the number of rows touched.</summary>
        Public Function RunStoredProcedure(ByVal reference As String, ByVal amount As Decimal) As Integer
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("dbo.usp_apply_endorsement", conn)
                    cmd.CommandType = CommandType.StoredProcedure
                    cmd.Parameters.AddWithValue("@Reference", reference)
                    cmd.Parameters.AddWithValue("@Amount", amount)
                    cmd.CommandTimeout = 60
                    Return cmd.ExecuteNonQuery()
                End Using
            End Using
        End Function

        ''' <summary>
        ''' Transit endorsement screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateEndorsementNo(ByVal rec As EndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.EndorsementNo) Then
                problems.Add("Endorsement no is required")
            ElseIf rec.EndorsementNo.Length > 12 Then
                problems.Add("Endorsement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit endorsement archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As EndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit endorsement archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit endorsement screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit endorsement archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit endorsement recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit endorsement screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2003, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit endorsement screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1998, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit endorsement extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit endorsement reports on for the nightly close.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EndorsementServiceRow) As List(Of String)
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
        ''' Transit endorsement posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit endorsement reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit endorsement reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
