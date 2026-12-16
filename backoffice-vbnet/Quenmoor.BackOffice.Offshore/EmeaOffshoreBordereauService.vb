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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Emea offshore bordereau record as stored by the back office.</summary>
    Public Class EmeaOffshoreBordereauServiceRow
        Public Property BordereauNo As String
        Public Property OffshoreRef As String
        Public Property ExpiryDate As Date
        Public Property ContactEmail As String
        Public Property GrossWeightKg As Decimal
        Public Property VoyageRef As String
        Public Property GrossAmount As Decimal
        Public Property Remarks As String
        Public Property LienFlag As Boolean
        Public Property PortOfDischarge As String
        Public Property PortOfLoading As String
        Public Property CreatedBy As String
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Emea offshore bordereau loads so finance can reconcile.
    ''' </summary>
    Public Class EmeaOffshoreBordereauService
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
        ''' Emea offshore bordereau reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateBordereauNo(ByVal rec As EmeaOffshoreBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BordereauNo) Then
                problems.Add("Bordereau no is required")
            ElseIf rec.BordereauNo.Length > 12 Then
                problems.Add("Bordereau no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore bordereau allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As EmeaOffshoreBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore bordereau reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaOffshoreBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1994, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore bordereau archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaOffshoreBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore bordereau validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaOffshoreBordereauServiceRow) As List(Of String)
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
        ''' Emea offshore bordereau re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaOffshoreBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore bordereau re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaOffshoreBordereauServiceRow) As List(Of String)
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
        ''' Emea offshore bordereau validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaOffshoreBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore bordereau flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaOffshoreBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore bordereau reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaOffshoreBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore bordereau loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaOffshoreBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore bordereau reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaOffshoreBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore bordereau reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaOffshoreBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2001, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore bordereau reports on once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaOffshoreBordereauByStatus(ByVal portOfDischarge As String) As List(Of EmeaOffshoreBordereauServiceRow)
            Dim result As New List(Of EmeaOffshoreBordereauServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, OFFSHORE_REF, EXPIRY_DATE, CONTACT_EMAIL, GROSS_WEIGHT_KG FROM dbo.EMEA_OFFSHORE_BORDEREAU WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreBordereauServiceRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore bordereau loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As EmeaOffshoreBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore bordereau reports on after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaOffshoreBordereauByPeriod(ByVal portOfLoading As String) As List(Of EmeaOffshoreBordereauServiceRow)
            Dim result As New List(Of EmeaOffshoreBordereauServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, OFFSHORE_REF, EXPIRY_DATE, CONTACT_EMAIL, GROSS_WEIGHT_KG FROM dbo.EMEA_OFFSHORE_BORDEREAU WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreBordereauServiceRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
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
