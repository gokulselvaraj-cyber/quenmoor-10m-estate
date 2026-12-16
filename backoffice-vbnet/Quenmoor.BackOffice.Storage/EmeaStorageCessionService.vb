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

Namespace Quenmoor.BackOffice.Storage

    ''' <summary>Emea storage cession record as stored by the back office.</summary>
    Public Class EmeaStorageCessionServiceRow
        Public Property CessionNo As String
        Public Property StorageRef As String
        Public Property ApprovedFlag As Boolean
        Public Property TaxAmount As Decimal
        Public Property BrokerRef As String
        Public Property NetAmount As Decimal
        Public Property ExpiryDate As Date
        Public Property LienFlag As Boolean
        Public Property VesselName As String
        Public Property VoyageRef As String
        Public Property SumInsured As Decimal
        Public Property StatusCode As String

    End Class

    ''' <summary>
    ''' Emea storage cession re-rates for the quarter-end accrual.
    ''' </summary>
    Public Class EmeaStorageCessionService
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
        ''' Emea storage cession posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCessionNo(ByVal rec As EmeaStorageCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CessionNo) Then
                problems.Add("Cession no is required")
            ElseIf rec.CessionNo.Length > 12 Then
                problems.Add("Cession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage cession reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As EmeaStorageCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 10 Then
                problems.Add("Storage ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage cession posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaStorageCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage cession screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaStorageCessionServiceRow) As List(Of String)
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
        ''' Emea storage cession recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaStorageCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage cession extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaStorageCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage cession archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaStorageCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2008, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage cession screens for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaStorageCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage cession posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaStorageCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage cession allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaStorageCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage cession re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaStorageCessionServiceRow) As List(Of String)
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
        ''' Emea storage cession allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaStorageCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage cession screens for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaStorageCessionOpen(ByVal expiryDate As Date) As List(Of EmeaStorageCessionServiceRow)
            Dim result As New List(Of EmeaStorageCessionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, TAX_AMOUNT, BROKER_REF FROM dbo.EMEA_STORAGE_CESSION WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStorageCessionServiceRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea storage cession loads for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As EmeaStorageCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage cession screens when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea storage cession reverses for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaStorageCessionOpen2(ByVal cessionNo As String) As List(Of EmeaStorageCessionServiceRow)
            Dim result As New List(Of EmeaStorageCessionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, TAX_AMOUNT, BROKER_REF FROM dbo.EMEA_STORAGE_CESSION WHERE CESSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cessionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStorageCessionServiceRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea storage cession approves for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea storage cession flags for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea storage cession approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCessionNo2(ByVal rec As EmeaStorageCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CessionNo) Then
                problems.Add("Cession no is required")
            ElseIf rec.CessionNo.Length > 12 Then
                problems.Add("Cession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage cession enriches after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaStorageCessionByStatus(ByVal taxAmount As Decimal) As List(Of EmeaStorageCessionServiceRow)
            Dim result As New List(Of EmeaStorageCessionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, TAX_AMOUNT, BROKER_REF FROM dbo.EMEA_STORAGE_CESSION WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStorageCessionServiceRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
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
