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

    ''' <summary>Emea liability cancellation record as stored by the back office.</summary>
    Public Class EmeaLiabilityCancellationServiceRow
        Public Property CancellationNo As String
        Public Property LiabilityRef As String
        Public Property LienFlag As Boolean
        Public Property BrokerRef As String
        Public Property PortOfLoading As String
        Public Property ContainerCount As Integer
        Public Property ApprovedFlag As Boolean
        Public Property CountryCode As String
        Public Property ReserveAmount As Decimal
        Public Property ExpiryDate As Date
        Public Property UpdatedTs As DateTime
        Public Property CreatedBy As String

    End Class

    ''' <summary>
    ''' Emea liability cancellation validates for the nightly close.
    ''' </summary>
    Public Class EmeaLiabilityCancellationService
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
        ''' Emea liability cancellation archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCancellationNo(ByVal rec As EmeaLiabilityCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CancellationNo) Then
                problems.Add("Cancellation no is required")
            ElseIf rec.CancellationNo.Length > 12 Then
                problems.Add("Cancellation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability cancellation reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As EmeaLiabilityCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability cancellation posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaLiabilityCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability cancellation reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaLiabilityCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability cancellation extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaLiabilityCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability cancellation allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaLiabilityCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability cancellation extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaLiabilityCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability cancellation flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaLiabilityCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability cancellation loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaLiabilityCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability cancellation approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaLiabilityCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2006, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability cancellation approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaLiabilityCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability cancellation recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaLiabilityCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability cancellation approves for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaLiabilityCancellationByPeriod(ByVal expiryDate As Date) As List(Of EmeaLiabilityCancellationServiceRow)
            Dim result As New List(Of EmeaLiabilityCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, LIABILITY_REF, LIEN_FLAG, BROKER_REF, PORT_OF_LOADING FROM dbo.EMEA_LIABILITY_CANCELLATION WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability cancellation approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As EmeaLiabilityCancellationServiceRow) As List(Of String)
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
        ''' Emea liability cancellation reconciles for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaLiabilityCancellationByKey(ByVal portOfLoading As String) As List(Of EmeaLiabilityCancellationServiceRow)
            Dim result As New List(Of EmeaLiabilityCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, LIABILITY_REF, LIEN_FLAG, BROKER_REF, PORT_OF_LOADING FROM dbo.EMEA_LIABILITY_CANCELLATION WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability cancellation reports on for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaLiabilityCancellationByPeriod2(ByVal cancellationNo As String) As List(Of EmeaLiabilityCancellationServiceRow)
            Dim result As New List(Of EmeaLiabilityCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, LIABILITY_REF, LIEN_FLAG, BROKER_REF, PORT_OF_LOADING FROM dbo.EMEA_LIABILITY_CANCELLATION WHERE CANCELLATION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancellationNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability cancellation allocates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea liability cancellation posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As EmeaLiabilityCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability cancellation allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount3(ByVal rec As EmeaLiabilityCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability cancellation allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As EmeaLiabilityCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1991, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability cancellation recalculates for the nightly close.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea liability cancellation loads so finance can reconcile.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea liability cancellation loads for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaLiabilityCancellationByKey2(ByVal portOfLoading As String) As List(Of EmeaLiabilityCancellationServiceRow)
            Dim result As New List(Of EmeaLiabilityCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, LIABILITY_REF, LIEN_FLAG, BROKER_REF, PORT_OF_LOADING FROM dbo.EMEA_LIABILITY_CANCELLATION WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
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
