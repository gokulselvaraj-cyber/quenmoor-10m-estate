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

    ''' <summary>Emea cargo currency record as stored by the back office.</summary>
    Public Class EmeaCargoCurrencyServiceRow
        Public Property CurrencyNo As String
        Public Property CargoRef As String
        Public Property UpdatedTs As DateTime
        Public Property VesselName As String
        Public Property ContactEmail As String
        Public Property CountryCode As String
        Public Property Quantity As Integer
        Public Property TaxAmount As Decimal
        Public Property VoyageRef As String

    End Class

    ''' <summary>
    ''' Emea cargo currency reverses before it reaches the ledger.
    ''' </summary>
    Public Class EmeaCargoCurrencyService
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
        ''' Emea cargo currency allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyNo(ByVal rec As EmeaCargoCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyNo) Then
                problems.Add("Currency no is required")
            ElseIf rec.CurrencyNo.Length > 12 Then
                problems.Add("Currency no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo currency reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As EmeaCargoCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo currency loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaCargoCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo currency flags for the nightly close.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaCargoCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo currency allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaCargoCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo currency reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaCargoCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo currency reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaCargoCurrencyServiceRow) As List(Of String)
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
        ''' Emea cargo currency reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaCargoCurrencyServiceRow) As List(Of String)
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
        ''' Emea cargo currency enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaCargoCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo currency allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaCargoCurrencyByPeriod(ByVal quantity As Integer) As List(Of EmeaCargoCurrencyServiceRow)
            Dim result As New List(Of EmeaCargoCurrencyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, CARGO_REF, UPDATED_TS, VESSEL_NAME, CONTACT_EMAIL FROM dbo.EMEA_CARGO_CURRENCY WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoCurrencyServiceRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo currency recalculates when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaCargoCurrencyByBroker(ByVal vesselName As String) As List(Of EmeaCargoCurrencyServiceRow)
            Dim result As New List(Of EmeaCargoCurrencyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, CARGO_REF, UPDATED_TS, VESSEL_NAME, CONTACT_EMAIL FROM dbo.EMEA_CARGO_CURRENCY WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoCurrencyServiceRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo currency extracts for the nightly close.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As EmeaCargoCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo currency archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As EmeaCargoCurrencyServiceRow) As List(Of String)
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
        ''' Emea cargo currency validates for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaCargoCurrencyByKey(ByVal quantity As Integer) As List(Of EmeaCargoCurrencyServiceRow)
            Dim result As New List(Of EmeaCargoCurrencyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, CARGO_REF, UPDATED_TS, VESSEL_NAME, CONTACT_EMAIL FROM dbo.EMEA_CARGO_CURRENCY WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoCurrencyServiceRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo currency approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As EmeaCargoCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2003, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo currency enriches for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaCargoCurrencyByPeriod2(ByVal currencyNo As String) As List(Of EmeaCargoCurrencyServiceRow)
            Dim result As New List(Of EmeaCargoCurrencyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, CARGO_REF, UPDATED_TS, VESSEL_NAME, CONTACT_EMAIL FROM dbo.EMEA_CARGO_CURRENCY WHERE CURRENCY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoCurrencyServiceRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo currency flags for the monthly bordereau.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea cargo currency approves for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaCargoCurrencyByKey2(ByVal updatedTs As DateTime) As List(Of EmeaCargoCurrencyServiceRow)
            Dim result As New List(Of EmeaCargoCurrencyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, CARGO_REF, UPDATED_TS, VESSEL_NAME, CONTACT_EMAIL FROM dbo.EMEA_CARGO_CURRENCY WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoCurrencyServiceRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo currency reconciles for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaCargoCurrencyByKey3(ByVal updatedTs As DateTime) As List(Of EmeaCargoCurrencyServiceRow)
            Dim result As New List(Of EmeaCargoCurrencyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, CARGO_REF, UPDATED_TS, VESSEL_NAME, CONTACT_EMAIL FROM dbo.EMEA_CARGO_CURRENCY WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoCurrencyServiceRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo currency re-rates for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaCargoCurrencyOpen(ByVal quantity As Integer) As List(Of EmeaCargoCurrencyServiceRow)
            Dim result As New List(Of EmeaCargoCurrencyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, CARGO_REF, UPDATED_TS, VESSEL_NAME, CONTACT_EMAIL FROM dbo.EMEA_CARGO_CURRENCY WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoCurrencyServiceRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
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
