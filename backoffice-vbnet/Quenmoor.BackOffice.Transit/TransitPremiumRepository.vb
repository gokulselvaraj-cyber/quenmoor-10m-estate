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

    ''' <summary>Transit premium record as stored by the back office.</summary>
    Public Class TransitPremiumRepositoryRow
        Public Property PremiumNo As String
        Public Property TransitRef As String
        Public Property CountryCode As String
        Public Property CreatedBy As String
        Public Property SumInsured As Decimal
        Public Property SurveyorRef As String
        Public Property CreatedTs As DateTime
        Public Property BrokerRef As String
        Public Property StatusCode As String
        Public Property LineCount As Integer
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Transit premium reports on so finance can reconcile.
    ''' </summary>
    Public Class TransitPremiumRepository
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
        ''' Transit premium posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePremiumNo(ByVal rec As TransitPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PremiumNo) Then
                problems.Add("Premium no is required")
            ElseIf rec.PremiumNo.Length > 12 Then
                problems.Add("Premium no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit premium posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit premium enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit premium flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As TransitPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit premium posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As TransitPremiumRepositoryRow) As List(Of String)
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
        ''' Transit premium extracts for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As TransitPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit premium posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As TransitPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit premium allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As TransitPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit premium validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As TransitPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit premium extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As TransitPremiumRepositoryRow) As List(Of String)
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
        ''' Transit premium posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitPremiumRepositoryRow) As List(Of String)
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
        ''' Transit premium reconciles for the quarter-end accrual.
        ''' </summary>
        Public Function FindTransitPremiumOpen(ByVal surveyorRef As String) As List(Of TransitPremiumRepositoryRow)
            Dim result As New List(Of TransitPremiumRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM dbo.TRANSIT_PREMIUM WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitPremiumRepositoryRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit premium screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As TransitPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit premium reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As TransitPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit premium reports on for the monthly bordereau.
        ''' </summary>
        Public Function FindTransitPremiumByStatus(ByVal transitRef As String) As List(Of TransitPremiumRepositoryRow)
            Dim result As New List(Of TransitPremiumRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM dbo.TRANSIT_PREMIUM WHERE TRANSIT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", transitRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitPremiumRepositoryRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit premium screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As TransitPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit premium approves for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As TransitPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit premium recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As TransitPremiumRepositoryRow) As List(Of String)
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
        ''' Transit premium reverses for sanction screening.
        ''' </summary>
        Private Function ValidateTransitRef2(ByVal rec As TransitPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit premium screens so finance can reconcile.
        ''' </summary>
        Public Function FindTransitPremiumByPeriod(ByVal surveyorRef As String) As List(Of TransitPremiumRepositoryRow)
            Dim result As New List(Of TransitPremiumRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM dbo.TRANSIT_PREMIUM WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitPremiumRepositoryRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit premium extracts for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
