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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance certificate record as stored by the back office.</summary>
    Public Class ReinsuranceCertificateProcessorRow
        Public Property CertificateNo As String
        Public Property ReinsuranceRef As String
        Public Property LineCount As Integer
        Public Property UpdatedTs As DateTime
        Public Property SumInsured As Decimal
        Public Property CreatedTs As DateTime
        Public Property RatePct As Decimal
        Public Property Priority As Integer
        Public Property VoyageRef As String
        Public Property CancelledFlag As Boolean
        Public Property PortOfDischarge As String

    End Class

    ''' <summary>
    ''' Reinsurance certificate recalculates ahead of the audit cut-off.
    ''' </summary>
    Public Class ReinsuranceCertificateProcessor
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
        ''' Reinsurance certificate re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateCertificateNo(ByVal rec As ReinsuranceCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CertificateNo) Then
                problems.Add("Certificate no is required")
            ElseIf rec.CertificateNo.Length > 12 Then
                problems.Add("Certificate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance certificate approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 10 Then
                problems.Add("Reinsurance ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance certificate flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ReinsuranceCertificateProcessorRow) As List(Of String)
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
        ''' Reinsurance certificate enriches for sanction screening.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ReinsuranceCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance certificate extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ReinsuranceCertificateProcessorRow) As List(Of String)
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
        ''' Reinsurance certificate posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ReinsuranceCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance certificate recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As ReinsuranceCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance certificate screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ReinsuranceCertificateProcessorRow) As List(Of String)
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
        ''' Reinsurance certificate archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ReinsuranceCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance certificate approves for sanction screening.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ReinsuranceCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance certificate extracts for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ReinsuranceCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance certificate flags once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance certificate loads for sanction screening.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance certificate reports on before it reaches the ledger.
        ''' </summary>
        Public Function FindReinsuranceCertificateByPeriod(ByVal priority As Integer) As List(Of ReinsuranceCertificateProcessorRow)
            Dim result As New List(Of ReinsuranceCertificateProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM dbo.REINSURANCE_CERTIFICATE WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCertificateProcessorRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance certificate validates for the claims handler queue.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Reinsurance certificate reverses for sanction screening.
        ''' </summary>
        Public Function FindReinsuranceCertificateOpen(ByVal lineCount As Integer) As List(Of ReinsuranceCertificateProcessorRow)
            Dim result As New List(Of ReinsuranceCertificateProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM dbo.REINSURANCE_CERTIFICATE WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCertificateProcessorRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance certificate re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As ReinsuranceCertificateProcessorRow) As List(Of String)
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
        ''' Reinsurance certificate enriches for the claims handler queue.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Reinsurance certificate enriches for sanction screening.
        ''' </summary>
        Public Function CalculateShare3(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance certificate loads before it reaches the ledger.
        ''' </summary>
        Public Function FindReinsuranceCertificateOpen2(ByVal certificateNo As String) As List(Of ReinsuranceCertificateProcessorRow)
            Dim result As New List(Of ReinsuranceCertificateProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM dbo.REINSURANCE_CERTIFICATE WHERE CERTIFICATE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", certificateNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCertificateProcessorRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance certificate approves for the nightly close.
        ''' </summary>
        Public Function FindReinsuranceCertificateByKey(ByVal reinsuranceRef As String) As List(Of ReinsuranceCertificateProcessorRow)
            Dim result As New List(Of ReinsuranceCertificateProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM dbo.REINSURANCE_CERTIFICATE WHERE REINSURANCE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reinsuranceRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCertificateProcessorRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance certificate loads so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance certificate extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReinsuranceRef2(ByVal rec As ReinsuranceCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 10 Then
                problems.Add("Reinsurance ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance certificate re-rates so finance can reconcile.
        ''' </summary>
        Public Function FindReinsuranceCertificateByStatus(ByVal portOfDischarge As String) As List(Of ReinsuranceCertificateProcessorRow)
            Dim result As New List(Of ReinsuranceCertificateProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM dbo.REINSURANCE_CERTIFICATE WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCertificateProcessorRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SumInsured = rdr.GetDecimal(4)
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
