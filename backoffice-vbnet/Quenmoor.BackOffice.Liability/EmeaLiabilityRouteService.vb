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

    ''' <summary>Emea liability route record as stored by the back office.</summary>
    Public Class EmeaLiabilityRouteServiceRow
        Public Property RouteNo As String
        Public Property LiabilityRef As String
        Public Property BrokerRef As String
        Public Property ContactEmail As String
        Public Property CreatedTs As DateTime
        Public Property DeductibleAmount As Decimal
        Public Property LineCount As Integer
        Public Property EffectiveDate As Date
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea liability route screens when the surveyor report arrives.
    ''' </summary>
    Public Class EmeaLiabilityRouteService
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
        ''' Emea liability route archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRouteNo(ByVal rec As EmeaLiabilityRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RouteNo) Then
                problems.Add("Route no is required")
            ElseIf rec.RouteNo.Length > 12 Then
                problems.Add("Route no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability route allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As EmeaLiabilityRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability route enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaLiabilityRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability route reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaLiabilityRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability route validates for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaLiabilityRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1992, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability route extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaLiabilityRouteServiceRow) As List(Of String)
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
        ''' Emea liability route screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaLiabilityRouteServiceRow) As List(Of String)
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
        ''' Emea liability route re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaLiabilityRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1991, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability route archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaLiabilityRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability route enriches when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaLiabilityRouteByPeriod(ByVal contactEmail As String) As List(Of EmeaLiabilityRouteServiceRow)
            Dim result As New List(Of EmeaLiabilityRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, LIABILITY_REF, BROKER_REF, CONTACT_EMAIL, CREATED_TS FROM dbo.EMEA_LIABILITY_ROUTE WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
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
