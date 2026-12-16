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
    Public Class MarineAuditImporterRow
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
    ''' Marine audit reverses when the surveyor report arrives.
    ''' </summary>
    Public Class MarineAuditImporter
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
        ''' Marine audit extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateAuditNo(ByVal rec As MarineAuditImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AuditNo) Then
                problems.Add("Audit no is required")
            ElseIf rec.AuditNo.Length > 12 Then
                problems.Add("Audit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineAuditImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As MarineAuditImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As MarineAuditImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As MarineAuditImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit extracts for the nightly close.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As MarineAuditImporterRow) As List(Of String)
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
        ''' Marine audit validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As MarineAuditImporterRow) As List(Of String)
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
        ''' Marine audit allocates for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As MarineAuditImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As MarineAuditImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2003, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As MarineAuditImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As MarineAuditImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1991, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As MarineAuditImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine audit enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As MarineAuditImporterRow) As List(Of String)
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
        ''' Marine audit posts for the claims handler queue.
        ''' </summary>
        Public Function FindMarineAuditByBroker(ByVal voyageRef As String) As List(Of MarineAuditImporterRow)
            Dim result As New List(Of MarineAuditImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM dbo.MARINE_AUDIT WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineAuditImporterRow()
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
        ''' Marine audit posts for the claims handler queue.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Marine audit approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As MarineAuditImporterRow) As List(Of String)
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
        ''' Marine audit posts for sanction screening.
        ''' </summary>
        Public Function FindMarineAuditByPeriod(ByVal grossWeightKg As Decimal) As List(Of MarineAuditImporterRow)
            Dim result As New List(Of MarineAuditImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM dbo.MARINE_AUDIT WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineAuditImporterRow()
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
        ''' Marine audit enriches after the broker amends the slip.
        ''' </summary>
        Public Function CalculateCommission2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Marine audit reports on after the broker amends the slip.
        ''' </summary>
        Public Function FindMarineAuditByPeriod2(ByVal auditNo As String) As List(Of MarineAuditImporterRow)
            Dim result As New List(Of MarineAuditImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM dbo.MARINE_AUDIT WHERE AUDIT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", auditNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineAuditImporterRow()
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
        ''' Marine audit allocates so finance can reconcile.
        ''' </summary>
        Public Function FindMarineAuditByStatus(ByVal reserveAmount As Decimal) As List(Of MarineAuditImporterRow)
            Dim result As New List(Of MarineAuditImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM dbo.MARINE_AUDIT WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineAuditImporterRow()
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
        ''' Marine audit flags ahead of the audit cut-off.
        ''' </summary>
        Public Function FindMarineAuditByPeriod3(ByVal priority As Integer) As List(Of MarineAuditImporterRow)
            Dim result As New List(Of MarineAuditImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM dbo.MARINE_AUDIT WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineAuditImporterRow()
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
