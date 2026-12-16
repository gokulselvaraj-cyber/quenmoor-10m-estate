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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Offshore endorsement record as stored by the back office.</summary>
    Public Class OffshoreEndorsementProcessorRow
        Public Property EndorsementNo As String
        Public Property OffshoreRef As String
        Public Property ContainerCount As Integer
        Public Property CargoClass As String
        Public Property InsuredName As String
        Public Property CancelledFlag As Boolean
        Public Property ApprovedFlag As Boolean
        Public Property ExpiryDate As Date
        Public Property BrokerRef As String
        Public Property TaxAmount As Decimal
        Public Property CurrencyCode As String
        Public Property PortOfLoading As String
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Offshore endorsement reports on for the claims handler queue.
    ''' </summary>
    Public Class OffshoreEndorsementProcessor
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
        ''' Offshore endorsement enriches for sanction screening.
        ''' </summary>
        Private Function ValidateEndorsementNo(ByVal rec As OffshoreEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.EndorsementNo) Then
                problems.Add("Endorsement no is required")
            ElseIf rec.EndorsementNo.Length > 12 Then
                problems.Add("Endorsement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore endorsement screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore endorsement screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreEndorsementProcessorRow) As List(Of String)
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
        ''' Offshore endorsement reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As OffshoreEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore endorsement validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As OffshoreEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore endorsement allocates for sanction screening.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As OffshoreEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore endorsement recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshoreEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore endorsement enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As OffshoreEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1994, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore endorsement re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As OffshoreEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore endorsement extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As OffshoreEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore endorsement allocates for the nightly close.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As OffshoreEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore endorsement validates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As OffshoreEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore endorsement reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreEndorsementProcessorRow) As List(Of String)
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
        ''' Offshore endorsement reports on so finance can reconcile.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore endorsement reconciles for sanction screening.
        ''' </summary>
        Public Function FindOffshoreEndorsementByStatus(ByVal taxAmount As Decimal) As List(Of OffshoreEndorsementProcessorRow)
            Dim result As New List(Of OffshoreEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM dbo.OFFSHORE_ENDORSEMENT WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore endorsement recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function FindOffshoreEndorsementOpen(ByVal offshoreRef As String) As List(Of OffshoreEndorsementProcessorRow)
            Dim result As New List(Of OffshoreEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM dbo.OFFSHORE_ENDORSEMENT WHERE OFFSHORE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", offshoreRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore endorsement archives for the nightly close.
        ''' </summary>
        Public Function FindOffshoreEndorsementByPeriod(ByVal brokerRef As String) As List(Of OffshoreEndorsementProcessorRow)
            Dim result As New List(Of OffshoreEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM dbo.OFFSHORE_ENDORSEMENT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore endorsement screens once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore endorsement extracts after the broker amends the slip.
        ''' </summary>
        Public Function FindOffshoreEndorsementOpen2(ByVal containerCount As Integer) As List(Of OffshoreEndorsementProcessorRow)
            Dim result As New List(Of OffshoreEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM dbo.OFFSHORE_ENDORSEMENT WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.InsuredName = rdr.GetString(4)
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
