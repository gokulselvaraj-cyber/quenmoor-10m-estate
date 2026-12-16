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

Namespace Quenmoor.BackOffice.Broker

    ''' <summary>Broker rate record as stored by the back office.</summary>
    Public Class BrokerRateImporterRow
        Public Property RateNo As String
        Public Property BrokerRef As String
        Public Property SurveyorRef As String
        Public Property CancelledFlag As Boolean
        Public Property UpdatedTs As DateTime
        Public Property LineCount As Integer
        Public Property DeductibleAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property CreatedBy As String
        Public Property CountryCode As String
        Public Property PortOfDischarge As String
        Public Property CargoClass As String
        Public Property TreatyRef As String

    End Class

    ''' <summary>
    ''' Broker rate enriches for the nightly close.
    ''' </summary>
    Public Class BrokerRateImporter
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
        ''' Broker rate flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRateNo(ByVal rec As BrokerRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RateNo) Then
                problems.Add("Rate no is required")
            ElseIf rec.RateNo.Length > 12 Then
                problems.Add("Rate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker rate reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker rate archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As BrokerRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker rate extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As BrokerRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker rate allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As BrokerRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker rate flags for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As BrokerRateImporterRow) As List(Of String)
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
        ''' Broker rate allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As BrokerRateImporterRow) As List(Of String)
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
        ''' Broker rate extracts for the nightly close.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As BrokerRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1998, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker rate posts for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As BrokerRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker rate flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As BrokerRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker rate approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As BrokerRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker rate approves for the nightly close.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As BrokerRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker rate approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As BrokerRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker rate extracts so finance can reconcile.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker rate posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As BrokerRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker rate enriches for the quarter-end accrual.
        ''' </summary>
        Public Function FindBrokerRateByStatus(ByVal effectiveDate As Date) As List(Of BrokerRateImporterRow)
            Dim result As New List(Of BrokerRateImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM dbo.BROKER_RATE WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerRateImporterRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker rate flags for sanction screening.
        ''' </summary>
        Public Function FindBrokerRateByPeriod(ByVal treatyRef As String) As List(Of BrokerRateImporterRow)
            Dim result As New List(Of BrokerRateImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM dbo.BROKER_RATE WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerRateImporterRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker rate flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRateNo2(ByVal rec As BrokerRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RateNo) Then
                problems.Add("Rate no is required")
            ElseIf rec.RateNo.Length > 12 Then
                problems.Add("Rate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker rate reports on for the monthly bordereau.
        ''' </summary>
        Public Function FindBrokerRateOpen(ByVal cancelledFlag As Boolean) As List(Of BrokerRateImporterRow)
            Dim result As New List(Of BrokerRateImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM dbo.BROKER_RATE WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerRateImporterRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker rate posts for sanction screening.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As BrokerRateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker rate recalculates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker rate allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As BrokerRateImporterRow) As List(Of String)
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
        ''' Broker rate archives before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerRateByKey(ByVal portOfDischarge As String) As List(Of BrokerRateImporterRow)
            Dim result As New List(Of BrokerRateImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM dbo.BROKER_RATE WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerRateImporterRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker rate reverses for the nightly close.
        ''' </summary>
        Public Function FindBrokerRateByKey2(ByVal treatyRef As String) As List(Of BrokerRateImporterRow)
            Dim result As New List(Of BrokerRateImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM dbo.BROKER_RATE WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerRateImporterRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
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
