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

    ''' <summary>Emea transit binder record as stored by the back office.</summary>
    Public Class EmeaTransitBinderServiceRow
        Public Property BinderNo As String
        Public Property TransitRef As String
        Public Property CreatedTs As DateTime
        Public Property NetAmount As Decimal
        Public Property InsuredName As String
        Public Property CargoClass As String
        Public Property CreatedBy As String
        Public Property VesselName As String
        Public Property CancelledFlag As Boolean
        Public Property PerilCode As String
        Public Property CurrencyCode As String
        Public Property UpdatedTs As DateTime

    End Class

    ''' <summary>
    ''' Emea transit binder archives once the treaty year rolls over.
    ''' </summary>
    Public Class EmeaTransitBinderService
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
        ''' Emea transit binder extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBinderNo(ByVal rec As EmeaTransitBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BinderNo) Then
                problems.Add("Binder no is required")
            ElseIf rec.BinderNo.Length > 12 Then
                problems.Add("Binder no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit binder enriches for sanction screening.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As EmeaTransitBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit binder loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaTransitBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit binder re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaTransitBinderServiceRow) As List(Of String)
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
        ''' Emea transit binder posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaTransitBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit binder screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaTransitBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit binder reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaTransitBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit binder validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaTransitBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit binder reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaTransitBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit binder loads so finance can reconcile.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaTransitBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit binder re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaTransitBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit binder reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaTransitBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1997, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit binder reverses for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As EmeaTransitBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit binder re-rates for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaTransitBinderOpen(ByVal netAmount As Decimal) As List(Of EmeaTransitBinderServiceRow)
            Dim result As New List(Of EmeaTransitBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, TRANSIT_REF, CREATED_TS, NET_AMOUNT, INSURED_NAME FROM dbo.EMEA_TRANSIT_BINDER WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit binder validates so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaTransitBinderByPeriod(ByVal vesselName As String) As List(Of EmeaTransitBinderServiceRow)
            Dim result As New List(Of EmeaTransitBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, TRANSIT_REF, CREATED_TS, NET_AMOUNT, INSURED_NAME FROM dbo.EMEA_TRANSIT_BINDER WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit binder screens before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaTransitBinderByBroker(ByVal perilCode As String) As List(Of EmeaTransitBinderServiceRow)
            Dim result As New List(Of EmeaTransitBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, TRANSIT_REF, CREATED_TS, NET_AMOUNT, INSURED_NAME FROM dbo.EMEA_TRANSIT_BINDER WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit binder validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As EmeaTransitBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit binder screens when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaTransitBinderByBroker2(ByVal binderNo As String) As List(Of EmeaTransitBinderServiceRow)
            Dim result As New List(Of EmeaTransitBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, TRANSIT_REF, CREATED_TS, NET_AMOUNT, INSURED_NAME FROM dbo.EMEA_TRANSIT_BINDER WHERE BINDER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", binderNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit binder re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
