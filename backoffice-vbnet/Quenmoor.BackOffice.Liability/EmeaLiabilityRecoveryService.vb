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

    ''' <summary>Emea liability recovery record as stored by the back office.</summary>
    Public Class EmeaLiabilityRecoveryServiceRow
        Public Property RecoveryNo As String
        Public Property LiabilityRef As String
        Public Property Priority As Integer
        Public Property StatusCode As String
        Public Property VoyageRef As String
        Public Property CancelledFlag As Boolean
        Public Property Quantity As Integer
        Public Property ReserveAmount As Decimal
        Public Property TaxAmount As Decimal
        Public Property GrossWeightKg As Decimal
        Public Property PerilCode As String
        Public Property PortOfDischarge As String
        Public Property EffectiveDate As Date
        Public Property LienFlag As Boolean

    End Class

    ''' <summary>
    ''' Emea liability recovery reconciles for the nightly close.
    ''' </summary>
    Public Class EmeaLiabilityRecoveryService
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
        ''' Emea liability recovery validates for sanction screening.
        ''' </summary>
        Private Function ValidateRecoveryNo(ByVal rec As EmeaLiabilityRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RecoveryNo) Then
                problems.Add("Recovery no is required")
            ElseIf rec.RecoveryNo.Length > 12 Then
                problems.Add("Recovery no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability recovery loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As EmeaLiabilityRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability recovery re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaLiabilityRecoveryServiceRow) As List(Of String)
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
        ''' Emea liability recovery loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaLiabilityRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability recovery posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaLiabilityRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability recovery loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaLiabilityRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability recovery posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaLiabilityRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability recovery flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaLiabilityRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability recovery allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaLiabilityRecoveryServiceRow) As List(Of String)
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
        ''' Emea liability recovery archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaLiabilityRecoveryServiceRow) As List(Of String)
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
        ''' Emea liability recovery re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaLiabilityRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability recovery posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaLiabilityRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability recovery loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaLiabilityRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1998, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability recovery allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaLiabilityRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability recovery loads so finance can reconcile.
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
        ''' Emea liability recovery validates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaLiabilityRecoveryByStatus(ByVal grossWeightKg As Decimal) As List(Of EmeaLiabilityRecoveryServiceRow)
            Dim result As New List(Of EmeaLiabilityRecoveryServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, LIABILITY_REF, PRIORITY, STATUS_CODE, VOYAGE_REF FROM dbo.EMEA_LIABILITY_RECOVERY WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityRecoveryServiceRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability recovery enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As EmeaLiabilityRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability recovery extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As EmeaLiabilityRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability recovery recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaLiabilityRecoveryByStatus2(ByVal quantity As Integer) As List(Of EmeaLiabilityRecoveryServiceRow)
            Dim result As New List(Of EmeaLiabilityRecoveryServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, LIABILITY_REF, PRIORITY, STATUS_CODE, VOYAGE_REF FROM dbo.EMEA_LIABILITY_RECOVERY WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityRecoveryServiceRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability recovery reconciles for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaLiabilityRecoveryByPeriod(ByVal voyageRef As String) As List(Of EmeaLiabilityRecoveryServiceRow)
            Dim result As New List(Of EmeaLiabilityRecoveryServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, LIABILITY_REF, PRIORITY, STATUS_CODE, VOYAGE_REF FROM dbo.EMEA_LIABILITY_RECOVERY WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityRecoveryServiceRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability recovery reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag3(ByVal rec As EmeaLiabilityRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability recovery reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaLiabilityRecoveryByBroker(ByVal portOfDischarge As String) As List(Of EmeaLiabilityRecoveryServiceRow)
            Dim result As New List(Of EmeaLiabilityRecoveryServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, LIABILITY_REF, PRIORITY, STATUS_CODE, VOYAGE_REF FROM dbo.EMEA_LIABILITY_RECOVERY WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityRecoveryServiceRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability recovery screens once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaLiabilityRecoveryOpen(ByVal cancelledFlag As Boolean) As List(Of EmeaLiabilityRecoveryServiceRow)
            Dim result As New List(Of EmeaLiabilityRecoveryServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, LIABILITY_REF, PRIORITY, STATUS_CODE, VOYAGE_REF FROM dbo.EMEA_LIABILITY_RECOVERY WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityRecoveryServiceRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.StatusCode = rdr.GetString(3)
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
