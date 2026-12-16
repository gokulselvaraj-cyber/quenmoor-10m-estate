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

    ''' <summary>Emea reinsurance binder record as stored by the back office.</summary>
    Public Class EmeaReinsuranceBinderServiceRow
        Public Property BinderNo As String
        Public Property ReinsuranceRef As String
        Public Property GrossWeightKg As Decimal
        Public Property SurveyorRef As String
        Public Property BrokerRef As String
        Public Property Quantity As Integer
        Public Property CargoClass As String
        Public Property PerilCode As String
        Public Property ApprovedFlag As Boolean
        Public Property RatePct As Decimal
        Public Property VoyageRef As String
        Public Property NetAmount As Decimal
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Emea reinsurance binder allocates so finance can reconcile.
    ''' </summary>
    Public Class EmeaReinsuranceBinderService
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
        ''' Emea reinsurance binder loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBinderNo(ByVal rec As EmeaReinsuranceBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BinderNo) Then
                problems.Add("Binder no is required")
            ElseIf rec.BinderNo.Length > 12 Then
                problems.Add("Binder no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance binder recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As EmeaReinsuranceBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance binder enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaReinsuranceBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance binder reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaReinsuranceBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance binder posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaReinsuranceBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance binder allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaReinsuranceBinderServiceRow) As List(Of String)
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
        ''' Emea reinsurance binder recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaReinsuranceBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance binder allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaReinsuranceBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance binder loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaReinsuranceBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance binder loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaReinsuranceBinderServiceRow) As List(Of String)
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
        ''' Emea reinsurance binder validates for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaReinsuranceBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance binder loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaReinsuranceBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance binder reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaReinsuranceBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance binder extracts after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaReinsuranceBinderOpen(ByVal surveyorRef As String) As List(Of EmeaReinsuranceBinderServiceRow)
            Dim result As New List(Of EmeaReinsuranceBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, REINSURANCE_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, BROKER_REF FROM dbo.EMEA_REINSURANCE_BINDER WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaReinsuranceBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea reinsurance binder archives after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaReinsuranceBinderByStatus(ByVal approvedFlag As Boolean) As List(Of EmeaReinsuranceBinderServiceRow)
            Dim result As New List(Of EmeaReinsuranceBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, REINSURANCE_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, BROKER_REF FROM dbo.EMEA_REINSURANCE_BINDER WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaReinsuranceBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea reinsurance binder approves for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaReinsuranceBinderByBroker(ByVal brokerRef As String) As List(Of EmeaReinsuranceBinderServiceRow)
            Dim result As New List(Of EmeaReinsuranceBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, REINSURANCE_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, BROKER_REF FROM dbo.EMEA_REINSURANCE_BINDER WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaReinsuranceBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea reinsurance binder posts when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaReinsuranceBinderByStatus2(ByVal priority As Integer) As List(Of EmeaReinsuranceBinderServiceRow)
            Dim result As New List(Of EmeaReinsuranceBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, REINSURANCE_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, BROKER_REF FROM dbo.EMEA_REINSURANCE_BINDER WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaReinsuranceBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea reinsurance binder reports on for sanction screening.
        ''' </summary>
        Public Function FindEmeaReinsuranceBinderByPeriod(ByVal quantity As Integer) As List(Of EmeaReinsuranceBinderServiceRow)
            Dim result As New List(Of EmeaReinsuranceBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, REINSURANCE_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, BROKER_REF FROM dbo.EMEA_REINSURANCE_BINDER WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaReinsuranceBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea reinsurance binder allocates after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaReinsuranceBinderByBroker2(ByVal cargoClass As String) As List(Of EmeaReinsuranceBinderServiceRow)
            Dim result As New List(Of EmeaReinsuranceBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, REINSURANCE_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, BROKER_REF FROM dbo.EMEA_REINSURANCE_BINDER WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaReinsuranceBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea reinsurance binder enriches for sanction screening.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea reinsurance binder reports on when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea reinsurance binder validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As EmeaReinsuranceBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance binder archives for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLoading2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
