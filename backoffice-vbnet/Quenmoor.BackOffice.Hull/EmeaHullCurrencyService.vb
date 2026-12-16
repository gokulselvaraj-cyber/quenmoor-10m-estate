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

    ''' <summary>Emea hull currency record as stored by the back office.</summary>
    Public Class EmeaHullCurrencyServiceRow
        Public Property CurrencyNo As String
        Public Property HullRef As String
        Public Property SumInsured As Decimal
        Public Property VesselName As String
        Public Property ExpiryDate As Date
        Public Property Quantity As Integer
        Public Property RatePct As Decimal
        Public Property ContactEmail As String
        Public Property EffectiveDate As Date
        Public Property ContainerCount As Integer

    End Class

    ''' <summary>
    ''' Emea hull currency recalculates before it reaches the ledger.
    ''' </summary>
    Public Class EmeaHullCurrencyService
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
        ''' Emea hull currency posts for the nightly close.
        ''' </summary>
        Private Function ValidateCurrencyNo(ByVal rec As EmeaHullCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyNo) Then
                problems.Add("Currency no is required")
            ElseIf rec.CurrencyNo.Length > 12 Then
                problems.Add("Currency no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull currency extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As EmeaHullCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull currency approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaHullCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull currency re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaHullCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull currency re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaHullCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2007, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull currency enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaHullCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull currency screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaHullCurrencyServiceRow) As List(Of String)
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
        ''' Emea hull currency reverses for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaHullCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull currency reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaHullCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2001, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull currency reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaHullCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull currency validates for sanction screening.
        ''' </summary>
        Public Function FindEmeaHullCurrencyByBroker(ByVal expiryDate As Date) As List(Of EmeaHullCurrencyServiceRow)
            Dim result As New List(Of EmeaHullCurrencyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, HULL_REF, SUM_INSURED, VESSEL_NAME, EXPIRY_DATE FROM dbo.EMEA_HULL_CURRENCY WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullCurrencyServiceRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull currency validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As EmeaHullCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
