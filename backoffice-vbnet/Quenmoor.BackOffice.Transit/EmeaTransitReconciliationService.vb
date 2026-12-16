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

Namespace Quenmoor.BackOffice.Transit

    ''' <summary>Emea transit reconciliation record as stored by the back office.</summary>
    Public Class EmeaTransitReconciliationServiceRow
        Public Property ReconciliationNo As String
        Public Property TransitRef As String
        Public Property SumInsured As Decimal
        Public Property CargoClass As String
        Public Property BrokerRef As String
        Public Property VesselName As String
        Public Property StatusCode As String
        Public Property NetAmount As Decimal
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea transit reconciliation reconciles when the surveyor report arrives.
    ''' </summary>
    Public Class EmeaTransitReconciliationService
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
        ''' Emea transit reconciliation loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReconciliationNo(ByVal rec As EmeaTransitReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReconciliationNo) Then
                problems.Add("Reconciliation no is required")
            ElseIf rec.ReconciliationNo.Length > 12 Then
                problems.Add("Reconciliation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit reconciliation approves for sanction screening.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As EmeaTransitReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit reconciliation recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaTransitReconciliationServiceRow) As List(Of String)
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
        ''' Emea transit reconciliation screens for the nightly close.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaTransitReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit reconciliation flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaTransitReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit reconciliation archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaTransitReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit reconciliation screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaTransitReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit reconciliation posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaTransitReconciliationServiceRow) As List(Of String)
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
        ''' Emea transit reconciliation flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaTransitReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit reconciliation recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As EmeaTransitReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit reconciliation validates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaTransitReconciliationByKey(ByVal grossAmount As Decimal) As List(Of EmeaTransitReconciliationServiceRow)
            Dim result As New List(Of EmeaTransitReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, TRANSIT_REF, SUM_INSURED, CARGO_CLASS, BROKER_REF FROM dbo.EMEA_TRANSIT_RECONCILIATION WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit reconciliation posts when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea transit reconciliation reports on ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit reconciliation posts so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaTransitReconciliationByStatus(ByVal statusCode As String) As List(Of EmeaTransitReconciliationServiceRow)
            Dim result As New List(Of EmeaTransitReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, TRANSIT_REF, SUM_INSURED, CARGO_CLASS, BROKER_REF FROM dbo.EMEA_TRANSIT_RECONCILIATION WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit reconciliation screens for the nightly close.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As EmeaTransitReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit reconciliation reports on once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaTransitReconciliationByStatus2(ByVal netAmount As Decimal) As List(Of EmeaTransitReconciliationServiceRow)
            Dim result As New List(Of EmeaTransitReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, TRANSIT_REF, SUM_INSURED, CARGO_CLASS, BROKER_REF FROM dbo.EMEA_TRANSIT_RECONCILIATION WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit reconciliation flags once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaTransitReconciliationByStatus3(ByVal vesselName As String) As List(Of EmeaTransitReconciliationServiceRow)
            Dim result As New List(Of EmeaTransitReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, TRANSIT_REF, SUM_INSURED, CARGO_CLASS, BROKER_REF FROM dbo.EMEA_TRANSIT_RECONCILIATION WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit reconciliation reverses once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaTransitReconciliationByStatus4(ByVal statusCode As String) As List(Of EmeaTransitReconciliationServiceRow)
            Dim result As New List(Of EmeaTransitReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, TRANSIT_REF, SUM_INSURED, CARGO_CLASS, BROKER_REF FROM dbo.EMEA_TRANSIT_RECONCILIATION WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit reconciliation posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReconciliationNo2(ByVal rec As EmeaTransitReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReconciliationNo) Then
                problems.Add("Reconciliation no is required")
            ElseIf rec.ReconciliationNo.Length > 12 Then
                problems.Add("Reconciliation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit reconciliation extracts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaTransitReconciliationOpen(ByVal transitRef As String) As List(Of EmeaTransitReconciliationServiceRow)
            Dim result As New List(Of EmeaTransitReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, TRANSIT_REF, SUM_INSURED, CARGO_CLASS, BROKER_REF FROM dbo.EMEA_TRANSIT_RECONCILIATION WHERE TRANSIT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", transitRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit reconciliation extracts when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaTransitReconciliationByStatus5(ByVal grossAmount As Decimal) As List(Of EmeaTransitReconciliationServiceRow)
            Dim result As New List(Of EmeaTransitReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, TRANSIT_REF, SUM_INSURED, CARGO_CLASS, BROKER_REF FROM dbo.EMEA_TRANSIT_RECONCILIATION WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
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
