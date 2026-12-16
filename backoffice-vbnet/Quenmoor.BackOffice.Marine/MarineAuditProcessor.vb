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

    ''' <summary>Marine audit record as stored by the back office.</summary>
    Public Class MarineAuditProcessorRow
        Public Property AuditNo As String
        Public Property MarineRef As String
        Public Property VesselName As String
        Public Property PortOfLoading As String
        Public Property BrokerRef As String
        Public Property TaxAmount As Decimal
        Public Property Priority As Integer
        Public Property GrossWeightKg As Decimal
        Public Property SettlementDate As Date
        Public Property VoyageRef As String
        Public Property ExpiryDate As Date
        Public Property StatusCode As String
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Marine audit loads before it reaches the ledger.
    ''' </summary>
    Public Class MarineAuditProcessor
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
        ''' Marine audit posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateAuditNo(ByVal rec As MarineAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AuditNo) Then
                problems.Add("Audit no is required")
            ElseIf rec.AuditNo.Length > 12 Then
                problems.Add("Audit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As MarineAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As MarineAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As MarineAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As MarineAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit re-rates for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As MarineAuditProcessorRow) As List(Of String)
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
        ''' Marine audit validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As MarineAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As MarineAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2003, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As MarineAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As MarineAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2010, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As MarineAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As MarineAuditProcessorRow) As List(Of String)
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
        ''' Marine audit re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine audit loads for the quarter-end accrual.
        ''' </summary>
        Public Function FindMarineAuditByBroker(ByVal vesselName As String) As List(Of MarineAuditProcessorRow)
            Dim result As New List(Of MarineAuditProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM dbo.MARINE_AUDIT WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineAuditProcessorRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine audit enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As MarineAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2003, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As MarineAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit loads for the claims handler queue.
        ''' </summary>
        Public Function FindMarineAuditByStatus(ByVal vesselName As String) As List(Of MarineAuditProcessorRow)
            Dim result As New List(Of MarineAuditProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM dbo.MARINE_AUDIT WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineAuditProcessorRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine audit re-rates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Marine audit allocates so finance can reconcile.
        ''' </summary>
        Public Function FindMarineAuditByKey(ByVal statusCode As String) As List(Of MarineAuditProcessorRow)
            Dim result As New List(Of MarineAuditProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM dbo.MARINE_AUDIT WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineAuditProcessorRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine audit screens for the quarter-end accrual.
        ''' </summary>
        Public Function FindMarineAuditByBroker2(ByVal auditNo As String) As List(Of MarineAuditProcessorRow)
            Dim result As New List(Of MarineAuditProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM dbo.MARINE_AUDIT WHERE AUDIT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", auditNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineAuditProcessorRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine audit re-rates for the nightly close.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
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
