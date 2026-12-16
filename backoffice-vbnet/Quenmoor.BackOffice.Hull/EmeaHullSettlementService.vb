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

    ''' <summary>Emea hull settlement record as stored by the back office.</summary>
    Public Class EmeaHullSettlementServiceRow
        Public Property SettlementNo As String
        Public Property HullRef As String
        Public Property SettlementDate As Date
        Public Property SurveyorRef As String
        Public Property CurrencyCode As String
        Public Property ContactEmail As String
        Public Property DeductibleAmount As Decimal
        Public Property Priority As Integer
        Public Property VoyageRef As String
        Public Property StatusCode As String

    End Class

    ''' <summary>
    ''' Emea hull settlement enriches once the treaty year rolls over.
    ''' </summary>
    Public Class EmeaHullSettlementService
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
        ''' Emea hull settlement reports on for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementNo(ByVal rec As EmeaHullSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SettlementNo) Then
                problems.Add("Settlement no is required")
            ElseIf rec.SettlementNo.Length > 12 Then
                problems.Add("Settlement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull settlement flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As EmeaHullSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull settlement loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaHullSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2008, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull settlement reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaHullSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull settlement extracts for the nightly close.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaHullSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull settlement screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaHullSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull settlement approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaHullSettlementServiceRow) As List(Of String)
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
        ''' Emea hull settlement archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaHullSettlementServiceRow) As List(Of String)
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
        ''' Emea hull settlement reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaHullSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull settlement reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaHullSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull settlement flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As EmeaHullSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull settlement reverses when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaHullSettlementByBroker(ByVal currencyCode As String) As List(Of EmeaHullSettlementServiceRow)
            Dim result As New List(Of EmeaHullSettlementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, HULL_REF, SETTLEMENT_DATE, SURVEYOR_REF, CURRENCY_CODE FROM dbo.EMEA_HULL_SETTLEMENT WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullSettlementServiceRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull settlement recalculates for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaHullSettlementByKey(ByVal hullRef As String) As List(Of EmeaHullSettlementServiceRow)
            Dim result As New List(Of EmeaHullSettlementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, HULL_REF, SETTLEMENT_DATE, SURVEYOR_REF, CURRENCY_CODE FROM dbo.EMEA_HULL_SETTLEMENT WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullSettlementServiceRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull settlement approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As EmeaHullSettlementServiceRow) As List(Of String)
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
        ''' Emea hull settlement flags before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaHullSettlementByKey2(ByVal deductibleAmount As Decimal) As List(Of EmeaHullSettlementServiceRow)
            Dim result As New List(Of EmeaHullSettlementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, HULL_REF, SETTLEMENT_DATE, SURVEYOR_REF, CURRENCY_CODE FROM dbo.EMEA_HULL_SETTLEMENT WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullSettlementServiceRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull settlement enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As EmeaHullSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull settlement archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As EmeaHullSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull settlement allocates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea hull settlement enriches so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaHullSettlementByBroker2(ByVal deductibleAmount As Decimal) As List(Of EmeaHullSettlementServiceRow)
            Dim result As New List(Of EmeaHullSettlementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, HULL_REF, SETTLEMENT_DATE, SURVEYOR_REF, CURRENCY_CODE FROM dbo.EMEA_HULL_SETTLEMENT WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullSettlementServiceRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull settlement archives when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea hull settlement recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea hull settlement archives before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaHullSettlementByKey3(ByVal statusCode As String) As List(Of EmeaHullSettlementServiceRow)
            Dim result As New List(Of EmeaHullSettlementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, HULL_REF, SETTLEMENT_DATE, SURVEYOR_REF, CURRENCY_CODE FROM dbo.EMEA_HULL_SETTLEMENT WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullSettlementServiceRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull settlement screens after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaHullSettlementByBroker3(ByVal settlementNo As String) As List(Of EmeaHullSettlementServiceRow)
            Dim result As New List(Of EmeaHullSettlementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, HULL_REF, SETTLEMENT_DATE, SURVEYOR_REF, CURRENCY_CODE FROM dbo.EMEA_HULL_SETTLEMENT WHERE SETTLEMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullSettlementServiceRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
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
