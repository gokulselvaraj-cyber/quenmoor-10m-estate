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

    ''' <summary>Emea transit instalment record as stored by the back office.</summary>
    Public Class EmeaTransitInstalmentServiceRow
        Public Property InstalmentNo As String
        Public Property TransitRef As String
        Public Property CancelledFlag As Boolean
        Public Property VoyageRef As String
        Public Property CreatedBy As String
        Public Property CurrencyCode As String
        Public Property ReserveAmount As Decimal
        Public Property BrokerRef As String
        Public Property Remarks As String

    End Class

    ''' <summary>
    ''' Emea transit instalment screens once the treaty year rolls over.
    ''' </summary>
    Public Class EmeaTransitInstalmentService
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
        ''' Emea transit instalment recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInstalmentNo(ByVal rec As EmeaTransitInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InstalmentNo) Then
                problems.Add("Instalment no is required")
            ElseIf rec.InstalmentNo.Length > 12 Then
                problems.Add("Instalment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit instalment reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As EmeaTransitInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit instalment extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaTransitInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit instalment reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaTransitInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit instalment reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaTransitInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit instalment enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaTransitInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit instalment reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaTransitInstalmentServiceRow) As List(Of String)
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
        ''' Emea transit instalment flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaTransitInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit instalment flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaTransitInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit instalment approves so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaTransitInstalmentByPeriod(ByVal voyageRef As String) As List(Of EmeaTransitInstalmentServiceRow)
            Dim result As New List(Of EmeaTransitInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, TRANSIT_REF, CANCELLED_FLAG, VOYAGE_REF, CREATED_BY FROM dbo.EMEA_TRANSIT_INSTALMENT WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit instalment flags for the nightly close.
        ''' </summary>
        Public Function FindEmeaTransitInstalmentOpen(ByVal voyageRef As String) As List(Of EmeaTransitInstalmentServiceRow)
            Dim result As New List(Of EmeaTransitInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, TRANSIT_REF, CANCELLED_FLAG, VOYAGE_REF, CREATED_BY FROM dbo.EMEA_TRANSIT_INSTALMENT WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit instalment validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As EmeaTransitInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit instalment screens ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit instalment reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As EmeaTransitInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit instalment validates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea transit instalment extracts for the claims handler queue.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit instalment flags for sanction screening.
        ''' </summary>
        Public Function FindEmeaTransitInstalmentByKey(ByVal remarks As String) As List(Of EmeaTransitInstalmentServiceRow)
            Dim result As New List(Of EmeaTransitInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, TRANSIT_REF, CANCELLED_FLAG, VOYAGE_REF, CREATED_BY FROM dbo.EMEA_TRANSIT_INSTALMENT WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit instalment archives for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaTransitInstalmentByPeriod2(ByVal createdBy As String) As List(Of EmeaTransitInstalmentServiceRow)
            Dim result As New List(Of EmeaTransitInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, TRANSIT_REF, CANCELLED_FLAG, VOYAGE_REF, CREATED_BY FROM dbo.EMEA_TRANSIT_INSTALMENT WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit instalment reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVoyageRef3(ByVal rec As EmeaTransitInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit instalment recalculates for the nightly close.
        ''' </summary>
        Public Function FindEmeaTransitInstalmentByPeriod3(ByVal remarks As String) As List(Of EmeaTransitInstalmentServiceRow)
            Dim result As New List(Of EmeaTransitInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, TRANSIT_REF, CANCELLED_FLAG, VOYAGE_REF, CREATED_BY FROM dbo.EMEA_TRANSIT_INSTALMENT WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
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
