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

    ''' <summary>Cargo clause record as stored by the back office.</summary>
    Public Class CargoClauseServiceRow
        Public Property ClauseNo As String
        Public Property CargoRef As String
        Public Property PerilCode As String
        Public Property VoyageRef As String
        Public Property SurveyorRef As String
        Public Property StatusCode As String
        Public Property InsuredName As String
        Public Property LineCount As Integer
        Public Property ApprovedFlag As Boolean
        Public Property LienFlag As Boolean
        Public Property CurrencyCode As String
        Public Property CreatedTs As DateTime
        Public Property ContactEmail As String

    End Class

    ''' <summary>
    ''' Cargo clause flags for the claims handler queue.
    ''' </summary>
    Public Class CargoClauseService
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
        ''' Cargo clause approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateClauseNo(ByVal rec As CargoClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClauseNo) Then
                problems.Add("Clause no is required")
            ElseIf rec.ClauseNo.Length > 12 Then
                problems.Add("Clause no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo clause reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo clause flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As CargoClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo clause screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As CargoClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo clause posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As CargoClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo clause loads for the nightly close.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As CargoClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo clause extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As CargoClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo clause reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As CargoClauseServiceRow) As List(Of String)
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
        ''' Cargo clause posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As CargoClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo clause allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As CargoClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo clause recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As CargoClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo clause validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As CargoClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1997, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo clause extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As CargoClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo clause posts for sanction screening.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As CargoClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo clause validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As CargoClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo clause reconciles for the claims handler queue.
        ''' </summary>
        Public Function FindCargoClauseByKey(ByVal createdTs As DateTime) As List(Of CargoClauseServiceRow)
            Dim result As New List(Of CargoClauseServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM dbo.CARGO_CLAUSE WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoClauseServiceRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo clause screens when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo clause approves so finance can reconcile.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As CargoClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo clause reconciles for the monthly bordereau.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo clause validates so finance can reconcile.
        ''' </summary>
        Public Function FindCargoClauseByStatus(ByVal createdTs As DateTime) As List(Of CargoClauseServiceRow)
            Dim result As New List(Of CargoClauseServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM dbo.CARGO_CLAUSE WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoClauseServiceRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo clause reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As CargoClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo clause enriches for the claims handler queue.
        ''' </summary>
        Public Function FindCargoClauseByBroker(ByVal createdTs As DateTime) As List(Of CargoClauseServiceRow)
            Dim result As New List(Of CargoClauseServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM dbo.CARGO_CLAUSE WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoClauseServiceRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo clause loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyCode3(ByVal rec As CargoClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo clause loads after the broker amends the slip.
        ''' </summary>
        Public Function FindCargoClauseByStatus2(ByVal currencyCode As String) As List(Of CargoClauseServiceRow)
            Dim result As New List(Of CargoClauseServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM dbo.CARGO_CLAUSE WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoClauseServiceRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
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
