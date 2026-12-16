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

    ''' <summary>Emea transit vessel record as stored by the back office.</summary>
    Public Class EmeaTransitVesselServiceRow
        Public Property VesselNo As String
        Public Property TransitRef As String
        Public Property ApprovedFlag As Boolean
        Public Property UpdatedTs As DateTime
        Public Property SettlementDate As Date
        Public Property RatePct As Decimal
        Public Property CreatedTs As DateTime
        Public Property DeductibleAmount As Decimal
        Public Property TreatyRef As String

    End Class

    ''' <summary>
    ''' Emea transit vessel flags for the nightly close.
    ''' </summary>
    Public Class EmeaTransitVesselService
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
        ''' Emea transit vessel re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVesselNo(ByVal rec As EmeaTransitVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselNo) Then
                problems.Add("Vessel no is required")
            ElseIf rec.VesselNo.Length > 12 Then
                problems.Add("Vessel no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit vessel enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As EmeaTransitVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit vessel reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaTransitVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit vessel reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaTransitVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit vessel screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaTransitVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2010, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit vessel validates for sanction screening.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaTransitVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit vessel reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaTransitVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit vessel archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaTransitVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit vessel approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaTransitVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit vessel screens for sanction screening.
        ''' </summary>
        Public Function FindEmeaTransitVesselOpen(ByVal approvedFlag As Boolean) As List(Of EmeaTransitVesselServiceRow)
            Dim result As New List(Of EmeaTransitVesselServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, TRANSIT_REF, APPROVED_FLAG, UPDATED_TS, SETTLEMENT_DATE FROM dbo.EMEA_TRANSIT_VESSEL WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitVesselServiceRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit vessel flags for the claims handler queue.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit vessel allocates for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaTransitVesselByPeriod(ByVal vesselNo As String) As List(Of EmeaTransitVesselServiceRow)
            Dim result As New List(Of EmeaTransitVesselServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, TRANSIT_REF, APPROVED_FLAG, UPDATED_TS, SETTLEMENT_DATE FROM dbo.EMEA_TRANSIT_VESSEL WHERE VESSEL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitVesselServiceRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit vessel flags when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaTransitVesselByBroker(ByVal deductibleAmount As Decimal) As List(Of EmeaTransitVesselServiceRow)
            Dim result As New List(Of EmeaTransitVesselServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, TRANSIT_REF, APPROVED_FLAG, UPDATED_TS, SETTLEMENT_DATE FROM dbo.EMEA_TRANSIT_VESSEL WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitVesselServiceRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit vessel flags once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit vessel enriches once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaTransitVesselByPeriod2(ByVal treatyRef As String) As List(Of EmeaTransitVesselServiceRow)
            Dim result As New List(Of EmeaTransitVesselServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, TRANSIT_REF, APPROVED_FLAG, UPDATED_TS, SETTLEMENT_DATE FROM dbo.EMEA_TRANSIT_VESSEL WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitVesselServiceRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit vessel allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As EmeaTransitVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit vessel archives when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea transit vessel archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As EmeaTransitVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit vessel re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaTransitVesselByStatus(ByVal createdTs As DateTime) As List(Of EmeaTransitVesselServiceRow)
            Dim result As New List(Of EmeaTransitVesselServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, TRANSIT_REF, APPROVED_FLAG, UPDATED_TS, SETTLEMENT_DATE FROM dbo.EMEA_TRANSIT_VESSEL WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitVesselServiceRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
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
