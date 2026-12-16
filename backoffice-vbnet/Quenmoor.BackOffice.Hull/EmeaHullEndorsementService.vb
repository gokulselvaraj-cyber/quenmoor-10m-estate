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

    ''' <summary>Emea hull endorsement record as stored by the back office.</summary>
    Public Class EmeaHullEndorsementServiceRow
        Public Property EndorsementNo As String
        Public Property HullRef As String
        Public Property CountryCode As String
        Public Property CreatedTs As DateTime
        Public Property SurveyorRef As String
        Public Property LineCount As Integer
        Public Property Priority As Integer
        Public Property TaxAmount As Decimal
        Public Property PortOfDischarge As String
        Public Property ApprovedFlag As Boolean

    End Class

    ''' <summary>
    ''' Emea hull endorsement flags ahead of the audit cut-off.
    ''' </summary>
    Public Class EmeaHullEndorsementService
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
        ''' Emea hull endorsement flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEndorsementNo(ByVal rec As EmeaHullEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.EndorsementNo) Then
                problems.Add("Endorsement no is required")
            ElseIf rec.EndorsementNo.Length > 12 Then
                problems.Add("Endorsement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull endorsement reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As EmeaHullEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull endorsement reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaHullEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull endorsement screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaHullEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1993, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull endorsement archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaHullEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull endorsement validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaHullEndorsementServiceRow) As List(Of String)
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
        ''' Emea hull endorsement archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaHullEndorsementServiceRow) As List(Of String)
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
        ''' Emea hull endorsement reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaHullEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull endorsement enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaHullEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull endorsement loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaHullEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull endorsement recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea hull endorsement approves when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaHullEndorsementByKey(ByVal taxAmount As Decimal) As List(Of EmeaHullEndorsementServiceRow)
            Dim result As New List(Of EmeaHullEndorsementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, HULL_REF, COUNTRY_CODE, CREATED_TS, SURVEYOR_REF FROM dbo.EMEA_HULL_ENDORSEMENT WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullEndorsementServiceRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.SurveyorRef = rdr.GetString(4)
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
