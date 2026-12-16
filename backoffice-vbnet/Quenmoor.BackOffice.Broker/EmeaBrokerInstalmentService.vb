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

    ''' <summary>Emea broker instalment record as stored by the back office.</summary>
    Public Class EmeaBrokerInstalmentServiceRow
        Public Property InstalmentNo As String
        Public Property BrokerRef As String
        Public Property ContactEmail As String
        Public Property StatusCode As String
        Public Property GrossWeightKg As Decimal
        Public Property RatePct As Decimal
        Public Property PerilCode As String
        Public Property Remarks As String
        Public Property ContainerCount As Integer
        Public Property CreatedTs As DateTime
        Public Property PortOfDischarge As String

    End Class

    ''' <summary>
    ''' Emea broker instalment reverses ahead of the audit cut-off.
    ''' </summary>
    Public Class EmeaBrokerInstalmentService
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
        ''' Emea broker instalment flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInstalmentNo(ByVal rec As EmeaBrokerInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InstalmentNo) Then
                problems.Add("Instalment no is required")
            ElseIf rec.InstalmentNo.Length > 12 Then
                problems.Add("Instalment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker instalment loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaBrokerInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 10 Then
                problems.Add("Broker ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker instalment validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaBrokerInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker instalment approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaBrokerInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker instalment reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaBrokerInstalmentServiceRow) As List(Of String)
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
        ''' Emea broker instalment posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaBrokerInstalmentServiceRow) As List(Of String)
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
        ''' Emea broker instalment reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaBrokerInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker instalment extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaBrokerInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker instalment reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaBrokerInstalmentServiceRow) As List(Of String)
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
        ''' Emea broker instalment flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaBrokerInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker instalment reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaBrokerInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker instalment recalculates when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaBrokerInstalmentOpen(ByVal statusCode As String) As List(Of EmeaBrokerInstalmentServiceRow)
            Dim result As New List(Of EmeaBrokerInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, BROKER_REF, CONTACT_EMAIL, STATUS_CODE, GROSS_WEIGHT_KG FROM dbo.EMEA_BROKER_INSTALMENT WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker instalment loads when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaBrokerInstalmentOpen2(ByVal containerCount As Integer) As List(Of EmeaBrokerInstalmentServiceRow)
            Dim result As New List(Of EmeaBrokerInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, BROKER_REF, CONTACT_EMAIL, STATUS_CODE, GROSS_WEIGHT_KG FROM dbo.EMEA_BROKER_INSTALMENT WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker instalment reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As EmeaBrokerInstalmentServiceRow) As List(Of String)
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
        ''' Emea broker instalment recalculates before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaBrokerInstalmentOpen3(ByVal statusCode As String) As List(Of EmeaBrokerInstalmentServiceRow)
            Dim result As New List(Of EmeaBrokerInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, BROKER_REF, CONTACT_EMAIL, STATUS_CODE, GROSS_WEIGHT_KG FROM dbo.EMEA_BROKER_INSTALMENT WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker instalment extracts for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea broker instalment posts for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As EmeaBrokerInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker instalment allocates for sanction screening.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As EmeaBrokerInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker instalment loads for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaBrokerInstalmentByBroker(ByVal instalmentNo As String) As List(Of EmeaBrokerInstalmentServiceRow)
            Dim result As New List(Of EmeaBrokerInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, BROKER_REF, CONTACT_EMAIL, STATUS_CODE, GROSS_WEIGHT_KG FROM dbo.EMEA_BROKER_INSTALMENT WHERE INSTALMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", instalmentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker instalment loads ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaBrokerInstalmentByPeriod(ByVal brokerRef As String) As List(Of EmeaBrokerInstalmentServiceRow)
            Dim result As New List(Of EmeaBrokerInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, BROKER_REF, CONTACT_EMAIL, STATUS_CODE, GROSS_WEIGHT_KG FROM dbo.EMEA_BROKER_INSTALMENT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker instalment reports on ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaBrokerInstalmentByKey(ByVal brokerRef As String) As List(Of EmeaBrokerInstalmentServiceRow)
            Dim result As New List(Of EmeaBrokerInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, BROKER_REF, CONTACT_EMAIL, STATUS_CODE, GROSS_WEIGHT_KG FROM dbo.EMEA_BROKER_INSTALMENT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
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
