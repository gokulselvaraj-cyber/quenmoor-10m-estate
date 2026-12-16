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

    ''' <summary>Offshore shipment record as stored by the back office.</summary>
    Public Class OffshoreShipmentProcessorRow
        Public Property ShipmentNo As String
        Public Property OffshoreRef As String
        Public Property UpdatedTs As DateTime
        Public Property Remarks As String
        Public Property CurrencyCode As String
        Public Property LineCount As Integer
        Public Property ContactEmail As String
        Public Property PortOfLoading As String
        Public Property BrokerRef As String
        Public Property SettlementDate As Date
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Offshore shipment extracts when the surveyor report arrives.
    ''' </summary>
    Public Class OffshoreShipmentProcessor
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
        ''' Offshore shipment reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateShipmentNo(ByVal rec As OffshoreShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ShipmentNo) Then
                problems.Add("Shipment no is required")
            ElseIf rec.ShipmentNo.Length > 12 Then
                problems.Add("Shipment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore shipment flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore shipment posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As OffshoreShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore shipment screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As OffshoreShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore shipment reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As OffshoreShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore shipment approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshoreShipmentProcessorRow) As List(Of String)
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
        ''' Offshore shipment allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As OffshoreShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore shipment re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As OffshoreShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore shipment posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As OffshoreShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore shipment approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As OffshoreShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1992, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore shipment validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As OffshoreShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore shipment archives for the nightly close.
        ''' </summary>
        Public Function FindOffshoreShipmentByKey(ByVal lineCount As Integer) As List(Of OffshoreShipmentProcessorRow)
            Dim result As New List(Of OffshoreShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, OFFSHORE_REF, UPDATED_TS, REMARKS, CURRENCY_CODE FROM dbo.OFFSHORE_SHIPMENT WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreShipmentProcessorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore shipment extracts for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As OffshoreShipmentProcessorRow) As List(Of String)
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
        ''' Offshore shipment extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As OffshoreShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore shipment approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfLoading2(ByVal rec As OffshoreShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore shipment re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As OffshoreShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore shipment reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As OffshoreShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore shipment reverses for the monthly bordereau.
        ''' </summary>
        Public Function FindOffshoreShipmentByStatus(ByVal shipmentNo As String) As List(Of OffshoreShipmentProcessorRow)
            Dim result As New List(Of OffshoreShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, OFFSHORE_REF, UPDATED_TS, REMARKS, CURRENCY_CODE FROM dbo.OFFSHORE_SHIPMENT WHERE SHIPMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", shipmentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreShipmentProcessorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore shipment approves for the nightly close.
        ''' </summary>
        Public Function FindOffshoreShipmentByBroker(ByVal brokerRef As String) As List(Of OffshoreShipmentProcessorRow)
            Dim result As New List(Of OffshoreShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, OFFSHORE_REF, UPDATED_TS, REMARKS, CURRENCY_CODE FROM dbo.OFFSHORE_SHIPMENT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreShipmentProcessorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore shipment re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Offshore shipment re-rates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindOffshoreShipmentByStatus2(ByVal brokerRef As String) As List(Of OffshoreShipmentProcessorRow)
            Dim result As New List(Of OffshoreShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, OFFSHORE_REF, UPDATED_TS, REMARKS, CURRENCY_CODE FROM dbo.OFFSHORE_SHIPMENT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreShipmentProcessorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore shipment reverses for sanction screening.
        ''' </summary>
        Public Function FindOffshoreShipmentByBroker2(ByVal brokerRef As String) As List(Of OffshoreShipmentProcessorRow)
            Dim result As New List(Of OffshoreShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, OFFSHORE_REF, UPDATED_TS, REMARKS, CURRENCY_CODE FROM dbo.OFFSHORE_SHIPMENT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreShipmentProcessorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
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
