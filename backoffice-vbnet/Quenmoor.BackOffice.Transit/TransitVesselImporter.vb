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

    ''' <summary>Transit vessel record as stored by the back office.</summary>
    Public Class TransitVesselImporterRow
        Public Property VesselNo As String
        Public Property TransitRef As String
        Public Property EffectiveDate As Date
        Public Property CountryCode As String
        Public Property PerilCode As String
        Public Property ReserveAmount As Decimal
        Public Property ContactEmail As String
        Public Property CreatedTs As DateTime
        Public Property CancelledFlag As Boolean

    End Class

    ''' <summary>
    ''' Transit vessel enriches for the claims handler queue.
    ''' </summary>
    Public Class TransitVesselImporter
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
        ''' Transit vessel validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselNo(ByVal rec As TransitVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselNo) Then
                problems.Add("Vessel no is required")
            ElseIf rec.VesselNo.Length > 12 Then
                problems.Add("Vessel no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit vessel reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit vessel screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As TransitVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1996, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit vessel enriches for sanction screening.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit vessel recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As TransitVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit vessel re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As TransitVesselImporterRow) As List(Of String)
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
        ''' Transit vessel posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As TransitVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit vessel archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As TransitVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2001, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit vessel screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As TransitVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit vessel loads when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitVesselOpen(ByVal perilCode As String) As List(Of TransitVesselImporterRow)
            Dim result As New List(Of TransitVesselImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, TRANSIT_REF, EFFECTIVE_DATE, COUNTRY_CODE, PERIL_CODE FROM dbo.TRANSIT_VESSEL WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitVesselImporterRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit vessel loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As TransitVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit vessel recalculates for the nightly close.
        ''' </summary>
        Public Function FindTransitVesselByPeriod(ByVal createdTs As DateTime) As List(Of TransitVesselImporterRow)
            Dim result As New List(Of TransitVesselImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, TRANSIT_REF, EFFECTIVE_DATE, COUNTRY_CODE, PERIL_CODE FROM dbo.TRANSIT_VESSEL WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitVesselImporterRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit vessel screens ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit vessel validates for the quarter-end accrual.
        ''' </summary>
        Public Function FindTransitVesselByPeriod2(ByVal vesselNo As String) As List(Of TransitVesselImporterRow)
            Dim result As New List(Of TransitVesselImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, TRANSIT_REF, EFFECTIVE_DATE, COUNTRY_CODE, PERIL_CODE FROM dbo.TRANSIT_VESSEL WHERE VESSEL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitVesselImporterRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit vessel posts once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit vessel allocates for the nightly close.
        ''' </summary>
        Private Function ValidateVesselNo2(ByVal rec As TransitVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselNo) Then
                problems.Add("Vessel no is required")
            ElseIf rec.VesselNo.Length > 12 Then
                problems.Add("Vessel no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit vessel posts when the surveyor report arrives.
        ''' </summary>
        Public Function FindTransitVesselOpen2(ByVal reserveAmount As Decimal) As List(Of TransitVesselImporterRow)
            Dim result As New List(Of TransitVesselImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, TRANSIT_REF, EFFECTIVE_DATE, COUNTRY_CODE, PERIL_CODE FROM dbo.TRANSIT_VESSEL WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitVesselImporterRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit vessel re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As TransitVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit vessel loads so finance can reconcile.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit vessel loads after the broker amends the slip.
        ''' </summary>
        Public Function FindTransitVesselByBroker(ByVal transitRef As String) As List(Of TransitVesselImporterRow)
            Dim result As New List(Of TransitVesselImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, TRANSIT_REF, EFFECTIVE_DATE, COUNTRY_CODE, PERIL_CODE FROM dbo.TRANSIT_VESSEL WHERE TRANSIT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", transitRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitVesselImporterRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit vessel re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePerilCode3(ByVal rec As TransitVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit vessel recalculates when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitVesselOpen3(ByVal effectiveDate As Date) As List(Of TransitVesselImporterRow)
            Dim result As New List(Of TransitVesselImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, TRANSIT_REF, EFFECTIVE_DATE, COUNTRY_CODE, PERIL_CODE FROM dbo.TRANSIT_VESSEL WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitVesselImporterRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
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
