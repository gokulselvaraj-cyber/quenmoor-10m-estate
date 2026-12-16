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

    ''' <summary>Broker reconciliation record as stored by the back office.</summary>
    Public Class BrokerReconciliationRepositoryRow
        Public Property ReconciliationNo As String
        Public Property BrokerRef As String
        Public Property LienFlag As Boolean
        Public Property CancelledFlag As Boolean
        Public Property SurveyorRef As String
        Public Property PortOfDischarge As String
        Public Property RatePct As Decimal
        Public Property UpdatedTs As DateTime
        Public Property VoyageRef As String

    End Class

    ''' <summary>
    ''' Broker reconciliation enriches ahead of the audit cut-off.
    ''' </summary>
    Public Class BrokerReconciliationRepository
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
        ''' Broker reconciliation validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReconciliationNo(ByVal rec As BrokerReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReconciliationNo) Then
                problems.Add("Reconciliation no is required")
            ElseIf rec.ReconciliationNo.Length > 12 Then
                problems.Add("Reconciliation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker reconciliation validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 10 Then
                problems.Add("Broker ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker reconciliation recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As BrokerReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker reconciliation allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As BrokerReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker reconciliation validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As BrokerReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker reconciliation re-rates for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As BrokerReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker reconciliation flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As BrokerReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker reconciliation validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As BrokerReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1992, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker reconciliation re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As BrokerReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker reconciliation reverses for the nightly close.
        ''' </summary>
        Public Function FindBrokerReconciliationByPeriod(ByVal brokerRef As String) As List(Of BrokerReconciliationRepositoryRow)
            Dim result As New List(Of BrokerReconciliationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM dbo.BROKER_RECONCILIATION WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerReconciliationRepositoryRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker reconciliation validates for the claims handler queue.
        ''' </summary>
        Public Function FindBrokerReconciliationByStatus(ByVal ratePct As Decimal) As List(Of BrokerReconciliationRepositoryRow)
            Dim result As New List(Of BrokerReconciliationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM dbo.BROKER_RECONCILIATION WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerReconciliationRepositoryRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker reconciliation recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As BrokerReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker reconciliation archives before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerReconciliationByKey(ByVal ratePct As Decimal) As List(Of BrokerReconciliationRepositoryRow)
            Dim result As New List(Of BrokerReconciliationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM dbo.BROKER_RECONCILIATION WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerReconciliationRepositoryRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker reconciliation posts for the nightly close.
        ''' </summary>
        Private Function ValidateReconciliationNo2(ByVal rec As BrokerReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReconciliationNo) Then
                problems.Add("Reconciliation no is required")
            ElseIf rec.ReconciliationNo.Length > 12 Then
                problems.Add("Reconciliation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker reconciliation allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As BrokerReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker reconciliation archives before it reaches the ledger.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker reconciliation screens for the nightly close.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker reconciliation reconciles so finance can reconcile.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Broker reconciliation flags after the broker amends the slip.
        ''' </summary>
        Public Function FindBrokerReconciliationByBroker(ByVal reconciliationNo As String) As List(Of BrokerReconciliationRepositoryRow)
            Dim result As New List(Of BrokerReconciliationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM dbo.BROKER_RECONCILIATION WHERE RECONCILIATION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reconciliationNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerReconciliationRepositoryRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker reconciliation loads after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker reconciliation flags for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfDischarge3(ByVal rec As BrokerReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker reconciliation recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function FindBrokerReconciliationByPeriod2(ByVal reconciliationNo As String) As List(Of BrokerReconciliationRepositoryRow)
            Dim result As New List(Of BrokerReconciliationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM dbo.BROKER_RECONCILIATION WHERE RECONCILIATION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reconciliationNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerReconciliationRepositoryRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker reconciliation reverses after the broker amends the slip.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker reconciliation extracts for the nightly close.
        ''' </summary>
        Public Function FindBrokerReconciliationByBroker2(ByVal ratePct As Decimal) As List(Of BrokerReconciliationRepositoryRow)
            Dim result As New List(Of BrokerReconciliationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM dbo.BROKER_RECONCILIATION WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerReconciliationRepositoryRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker reconciliation approves ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
