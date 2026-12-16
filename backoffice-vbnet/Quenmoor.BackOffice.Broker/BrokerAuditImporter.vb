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

    ''' <summary>Broker audit record as stored by the back office.</summary>
    Public Class BrokerAuditImporterRow
        Public Property AuditNo As String
        Public Property BrokerRef As String
        Public Property CountryCode As String
        Public Property CurrencyCode As String
        Public Property VesselName As String
        Public Property SumInsured As Decimal
        Public Property ContainerCount As Integer
        Public Property Priority As Integer
        Public Property PerilCode As String
        Public Property GrossWeightKg As Decimal
        Public Property SurveyorRef As String
        Public Property ApprovedFlag As Boolean
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Broker audit re-rates ahead of the audit cut-off.
    ''' </summary>
    Public Class BrokerAuditImporter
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
        ''' Broker audit extracts for sanction screening.
        ''' </summary>
        Private Function ValidateAuditNo(ByVal rec As BrokerAuditImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AuditNo) Then
                problems.Add("Audit no is required")
            ElseIf rec.AuditNo.Length > 12 Then
                problems.Add("Audit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker audit extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerAuditImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker audit reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As BrokerAuditImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker audit posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As BrokerAuditImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker audit validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As BrokerAuditImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker audit archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As BrokerAuditImporterRow) As List(Of String)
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
        ''' Broker audit approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As BrokerAuditImporterRow) As List(Of String)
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
        ''' Broker audit loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As BrokerAuditImporterRow) As List(Of String)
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
        ''' Broker audit flags for the claims handler queue.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As BrokerAuditImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker audit enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As BrokerAuditImporterRow) As List(Of String)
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
        ''' Broker audit reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As BrokerAuditImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker audit reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As BrokerAuditImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker audit extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As BrokerAuditImporterRow) As List(Of String)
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
        ''' Broker audit loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As BrokerAuditImporterRow) As List(Of String)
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
        ''' Broker audit recalculates after the broker amends the slip.
        ''' </summary>
        Public Function FindBrokerAuditByStatus(ByVal currencyCode As String) As List(Of BrokerAuditImporterRow)
            Dim result As New List(Of BrokerAuditImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, BROKER_REF, COUNTRY_CODE, CURRENCY_CODE, VESSEL_NAME FROM dbo.BROKER_AUDIT WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerAuditImporterRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker audit loads ahead of the audit cut-off.
        ''' </summary>
        Public Function FindBrokerAuditByPeriod(ByVal brokerRef As String) As List(Of BrokerAuditImporterRow)
            Dim result As New List(Of BrokerAuditImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, BROKER_REF, COUNTRY_CODE, CURRENCY_CODE, VESSEL_NAME FROM dbo.BROKER_AUDIT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerAuditImporterRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker audit reports on once the treaty year rolls over.
        ''' </summary>
        Public Function FindBrokerAuditByBroker(ByVal auditNo As String) As List(Of BrokerAuditImporterRow)
            Dim result As New List(Of BrokerAuditImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, BROKER_REF, COUNTRY_CODE, CURRENCY_CODE, VESSEL_NAME FROM dbo.BROKER_AUDIT WHERE AUDIT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", auditNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerAuditImporterRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker audit reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindBrokerAuditOpen(ByVal priority As Integer) As List(Of BrokerAuditImporterRow)
            Dim result As New List(Of BrokerAuditImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, BROKER_REF, COUNTRY_CODE, CURRENCY_CODE, VESSEL_NAME FROM dbo.BROKER_AUDIT WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerAuditImporterRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker audit posts when the surveyor report arrives.
        ''' </summary>
        Public Function FindBrokerAuditByBroker2(ByVal brokerRef As String) As List(Of BrokerAuditImporterRow)
            Dim result As New List(Of BrokerAuditImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, BROKER_REF, COUNTRY_CODE, CURRENCY_CODE, VESSEL_NAME FROM dbo.BROKER_AUDIT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerAuditImporterRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker audit reports on before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerAuditByBroker3(ByVal perilCode As String) As List(Of BrokerAuditImporterRow)
            Dim result As New List(Of BrokerAuditImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, BROKER_REF, COUNTRY_CODE, CURRENCY_CODE, VESSEL_NAME FROM dbo.BROKER_AUDIT WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerAuditImporterRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker audit loads before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerAuditByKey(ByVal approvedFlag As Boolean) As List(Of BrokerAuditImporterRow)
            Dim result As New List(Of BrokerAuditImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, BROKER_REF, COUNTRY_CODE, CURRENCY_CODE, VESSEL_NAME FROM dbo.BROKER_AUDIT WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerAuditImporterRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker audit flags so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker audit extracts for the monthly bordereau.
        ''' </summary>
        Public Function FindBrokerAuditOpen2(ByVal sumInsured As Decimal) As List(Of BrokerAuditImporterRow)
            Dim result As New List(Of BrokerAuditImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, BROKER_REF, COUNTRY_CODE, CURRENCY_CODE, VESSEL_NAME FROM dbo.BROKER_AUDIT WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerAuditImporterRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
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
