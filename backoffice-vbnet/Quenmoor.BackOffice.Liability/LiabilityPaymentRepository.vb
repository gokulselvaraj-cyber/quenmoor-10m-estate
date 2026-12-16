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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Liability payment record as stored by the back office.</summary>
    Public Class LiabilityPaymentRepositoryRow
        Public Property PaymentNo As String
        Public Property LiabilityRef As String
        Public Property TreatyRef As String
        Public Property ContainerCount As Integer
        Public Property VoyageRef As String
        Public Property ReserveAmount As Decimal
        Public Property CurrencyCode As String
        Public Property SurveyorRef As String
        Public Property LienFlag As Boolean
        Public Property PerilCode As String
        Public Property ApprovedFlag As Boolean

    End Class

    ''' <summary>
    ''' Liability payment posts so finance can reconcile.
    ''' </summary>
    Public Class LiabilityPaymentRepository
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
        ''' Liability payment reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePaymentNo(ByVal rec As LiabilityPaymentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PaymentNo) Then
                problems.Add("Payment no is required")
            ElseIf rec.PaymentNo.Length > 12 Then
                problems.Add("Payment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability payment extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityPaymentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 10 Then
                problems.Add("Liability ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability payment re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As LiabilityPaymentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability payment reports on for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As LiabilityPaymentRepositoryRow) As List(Of String)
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
        ''' Liability payment extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As LiabilityPaymentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability payment posts for the nightly close.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As LiabilityPaymentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability payment reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As LiabilityPaymentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability payment loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As LiabilityPaymentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability payment reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As LiabilityPaymentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability payment flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As LiabilityPaymentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability payment extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As LiabilityPaymentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability payment enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As LiabilityPaymentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability payment flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As LiabilityPaymentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability payment reports on after the broker amends the slip.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Liability payment flags when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability payment posts when the vessel changes flag.
        ''' </summary>
        Public Function FindLiabilityPaymentByKey(ByVal surveyorRef As String) As List(Of LiabilityPaymentRepositoryRow)
            Dim result As New List(Of LiabilityPaymentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM dbo.LIABILITY_PAYMENT WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityPaymentRepositoryRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability payment flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateSurveyorRef3(ByVal rec As LiabilityPaymentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability payment enriches for the monthly bordereau.
        ''' </summary>
        Public Function FindLiabilityPaymentByKey2(ByVal approvedFlag As Boolean) As List(Of LiabilityPaymentRepositoryRow)
            Dim result As New List(Of LiabilityPaymentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM dbo.LIABILITY_PAYMENT WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityPaymentRepositoryRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability payment enriches for sanction screening.
        ''' </summary>
        Private Function ValidateLiabilityRef2(ByVal rec As LiabilityPaymentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 10 Then
                problems.Add("Liability ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability payment reports on when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability payment re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability payment loads for the claims handler queue.
        ''' </summary>
        Public Function FindLiabilityPaymentByPeriod(ByVal perilCode As String) As List(Of LiabilityPaymentRepositoryRow)
            Dim result As New List(Of LiabilityPaymentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM dbo.LIABILITY_PAYMENT WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityPaymentRepositoryRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability payment archives for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability payment allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As LiabilityPaymentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability payment reports on once the treaty year rolls over.
        ''' </summary>
        Public Function FindLiabilityPaymentByPeriod2(ByVal paymentNo As String) As List(Of LiabilityPaymentRepositoryRow)
            Dim result As New List(Of LiabilityPaymentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM dbo.LIABILITY_PAYMENT WHERE PAYMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", paymentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityPaymentRepositoryRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.VoyageRef = rdr.GetString(4)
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
