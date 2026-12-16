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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Marine salvage record as stored by the back office.</summary>
    Public Class MarineSalvageCalculatorRow
        Public Property SalvageNo As String
        Public Property MarineRef As String
        Public Property StatusCode As String
        Public Property CreatedBy As String
        Public Property LineCount As Integer
        Public Property VoyageRef As String
        Public Property TreatyRef As String
        Public Property ContactEmail As String
        Public Property ReserveAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property Priority As Integer
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Marine salvage validates when the vessel changes flag.
    ''' </summary>
    Public Class MarineSalvageCalculator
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
        ''' Marine salvage re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateSalvageNo(ByVal rec As MarineSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SalvageNo) Then
                problems.Add("Salvage no is required")
            ElseIf rec.SalvageNo.Length > 12 Then
                problems.Add("Salvage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine salvage enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine salvage reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As MarineSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine salvage extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As MarineSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine salvage allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As MarineSalvageCalculatorRow) As List(Of String)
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
        ''' Marine salvage reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As MarineSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine salvage archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As MarineSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine salvage reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As MarineSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine salvage reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As MarineSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine salvage re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As MarineSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine salvage reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As MarineSalvageCalculatorRow) As List(Of String)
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
        ''' Marine salvage approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As MarineSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine salvage flags for the nightly close.
        ''' </summary>
        Public Function FindMarineSalvageByStatus(ByVal lienFlag As Boolean) As List(Of MarineSalvageCalculatorRow)
            Dim result As New List(Of MarineSalvageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM dbo.MARINE_SALVAGE WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineSalvageCalculatorRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine salvage reconciles after the broker amends the slip.
        ''' </summary>
        Public Function FindMarineSalvageByBroker(ByVal priority As Integer) As List(Of MarineSalvageCalculatorRow)
            Dim result As New List(Of MarineSalvageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM dbo.MARINE_SALVAGE WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineSalvageCalculatorRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine salvage screens for sanction screening.
        ''' </summary>
        Public Function FindMarineSalvageByKey(ByVal reserveAmount As Decimal) As List(Of MarineSalvageCalculatorRow)
            Dim result As New List(Of MarineSalvageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM dbo.MARINE_SALVAGE WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineSalvageCalculatorRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine salvage screens when the surveyor report arrives.
        ''' </summary>
        Public Function FindMarineSalvageByKey2(ByVal salvageNo As String) As List(Of MarineSalvageCalculatorRow)
            Dim result As New List(Of MarineSalvageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM dbo.MARINE_SALVAGE WHERE SALVAGE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", salvageNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineSalvageCalculatorRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine salvage re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function FindMarineSalvageByPeriod(ByVal voyageRef As String) As List(Of MarineSalvageCalculatorRow)
            Dim result As New List(Of MarineSalvageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM dbo.MARINE_SALVAGE WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineSalvageCalculatorRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine salvage flags for the nightly close.
        ''' </summary>
        Private Function ValidateMarineRef2(ByVal rec As MarineSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine salvage allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As MarineSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine salvage reports on for the nightly close.
        ''' </summary>
        Public Function FindMarineSalvageByStatus2(ByVal lienFlag As Boolean) As List(Of MarineSalvageCalculatorRow)
            Dim result As New List(Of MarineSalvageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM dbo.MARINE_SALVAGE WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineSalvageCalculatorRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine salvage flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedBy3(ByVal rec As MarineSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine salvage extracts for sanction screening.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine salvage enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As MarineSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
