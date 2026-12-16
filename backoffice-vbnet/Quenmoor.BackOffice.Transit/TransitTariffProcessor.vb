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

    ''' <summary>Transit tariff record as stored by the back office.</summary>
    Public Class TransitTariffProcessorRow
        Public Property TariffNo As String
        Public Property TransitRef As String
        Public Property ApprovedFlag As Boolean
        Public Property CountryCode As String
        Public Property ExpiryDate As Date
        Public Property LineCount As Integer
        Public Property Quantity As Integer
        Public Property Priority As Integer
        Public Property ContactEmail As String
        Public Property BrokerRef As String
        Public Property PortOfLoading As String
        Public Property CurrencyCode As String
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Transit tariff extracts when the surveyor report arrives.
    ''' </summary>
    Public Class TransitTariffProcessor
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
        ''' Transit tariff loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateTariffNo(ByVal rec As TransitTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TariffNo) Then
                problems.Add("Tariff no is required")
            ElseIf rec.TariffNo.Length > 12 Then
                problems.Add("Tariff no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit tariff re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 12 Then
                problems.Add("Transit ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit tariff allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As TransitTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit tariff reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit tariff loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As TransitTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1992, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit tariff screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As TransitTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit tariff allocates for the nightly close.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As TransitTariffProcessorRow) As List(Of String)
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
        ''' Transit tariff allocates for the nightly close.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitTariffProcessorRow) As List(Of String)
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
        ''' Transit tariff loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As TransitTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit tariff validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As TransitTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit tariff posts so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As TransitTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit tariff validates for sanction screening.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As TransitTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit tariff validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As TransitTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit tariff approves before it reaches the ledger.
        ''' </summary>
        Public Function FindTransitTariffOpen(ByVal contactEmail As String) As List(Of TransitTariffProcessorRow)
            Dim result As New List(Of TransitTariffProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM dbo.TRANSIT_TARIFF WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitTariffProcessorRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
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
