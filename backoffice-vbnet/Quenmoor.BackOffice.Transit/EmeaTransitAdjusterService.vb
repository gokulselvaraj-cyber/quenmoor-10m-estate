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

    ''' <summary>Emea transit adjuster record as stored by the back office.</summary>
    Public Class EmeaTransitAdjusterServiceRow
        Public Property AdjusterNo As String
        Public Property TransitRef As String
        Public Property LienFlag As Boolean
        Public Property CargoClass As String
        Public Property NetAmount As Decimal
        Public Property ContainerCount As Integer
        Public Property PerilCode As String
        Public Property TreatyRef As String
        Public Property PortOfDischarge As String
        Public Property CreatedBy As String
        Public Property StatusCode As String
        Public Property PortOfLoading As String

    End Class

    ''' <summary>
    ''' Emea transit adjuster posts for the quarter-end accrual.
    ''' </summary>
    Public Class EmeaTransitAdjusterService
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
        ''' Emea transit adjuster recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateAdjusterNo(ByVal rec As EmeaTransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AdjusterNo) Then
                problems.Add("Adjuster no is required")
            ElseIf rec.AdjusterNo.Length > 12 Then
                problems.Add("Adjuster no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit adjuster posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As EmeaTransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit adjuster allocates for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaTransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit adjuster loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaTransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit adjuster loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaTransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 5000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit adjuster screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaTransitAdjusterServiceRow) As List(Of String)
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
        ''' Emea transit adjuster posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaTransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit adjuster reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaTransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit adjuster reverses for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaTransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit adjuster posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaTransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit adjuster reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaTransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit adjuster enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaTransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit adjuster extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As EmeaTransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit adjuster reports on for the nightly close.
        ''' </summary>
        Public Function FindEmeaTransitAdjusterByBroker(ByVal perilCode As String) As List(Of EmeaTransitAdjusterServiceRow)
            Dim result As New List(Of EmeaTransitAdjusterServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, TRANSIT_REF, LIEN_FLAG, CARGO_CLASS, NET_AMOUNT FROM dbo.EMEA_TRANSIT_ADJUSTER WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitAdjusterServiceRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit adjuster flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateAdjusterNo2(ByVal rec As EmeaTransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AdjusterNo) Then
                problems.Add("Adjuster no is required")
            ElseIf rec.AdjusterNo.Length > 12 Then
                problems.Add("Adjuster no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit adjuster posts after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaTransitAdjusterByKey(ByVal lienFlag As Boolean) As List(Of EmeaTransitAdjusterServiceRow)
            Dim result As New List(Of EmeaTransitAdjusterServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, TRANSIT_REF, LIEN_FLAG, CARGO_CLASS, NET_AMOUNT FROM dbo.EMEA_TRANSIT_ADJUSTER WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitAdjusterServiceRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit adjuster enriches for the monthly bordereau.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit adjuster approves for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit adjuster reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaTransitAdjusterByPeriod(ByVal portOfLoading As String) As List(Of EmeaTransitAdjusterServiceRow)
            Dim result As New List(Of EmeaTransitAdjusterServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, TRANSIT_REF, LIEN_FLAG, CARGO_CLASS, NET_AMOUNT FROM dbo.EMEA_TRANSIT_ADJUSTER WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitAdjusterServiceRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit adjuster flags ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaTransitAdjusterByStatus(ByVal containerCount As Integer) As List(Of EmeaTransitAdjusterServiceRow)
            Dim result As New List(Of EmeaTransitAdjusterServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, TRANSIT_REF, LIEN_FLAG, CARGO_CLASS, NET_AMOUNT FROM dbo.EMEA_TRANSIT_ADJUSTER WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitAdjusterServiceRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit adjuster enriches for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfLoading2(ByVal rec As EmeaTransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit adjuster posts after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaTransitAdjusterByBroker2(ByVal createdBy As String) As List(Of EmeaTransitAdjusterServiceRow)
            Dim result As New List(Of EmeaTransitAdjusterServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, TRANSIT_REF, LIEN_FLAG, CARGO_CLASS, NET_AMOUNT FROM dbo.EMEA_TRANSIT_ADJUSTER WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitAdjusterServiceRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit adjuster reports on when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea transit adjuster reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaTransitAdjusterOpen(ByVal treatyRef As String) As List(Of EmeaTransitAdjusterServiceRow)
            Dim result As New List(Of EmeaTransitAdjusterServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, TRANSIT_REF, LIEN_FLAG, CARGO_CLASS, NET_AMOUNT FROM dbo.EMEA_TRANSIT_ADJUSTER WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitAdjusterServiceRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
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
