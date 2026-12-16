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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Hull settlement record as stored by the back office.</summary>
    Public Class HullSettlementImporterRow
        Public Property SettlementNo As String
        Public Property HullRef As String
        Public Property VesselName As String
        Public Property RatePct As Decimal
        Public Property EffectiveDate As Date
        Public Property CreatedTs As DateTime
        Public Property CreatedBy As String
        Public Property TreatyRef As String
        Public Property DeductibleAmount As Decimal
        Public Property Quantity As Integer
        Public Property UpdatedTs As DateTime
        Public Property CargoClass As String
        Public Property LienFlag As Boolean

    End Class

    ''' <summary>
    ''' Hull settlement loads for the nightly close.
    ''' </summary>
    Public Class HullSettlementImporter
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
        ''' Hull settlement validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSettlementNo(ByVal rec As HullSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SettlementNo) Then
                problems.Add("Settlement no is required")
            ElseIf rec.SettlementNo.Length > 12 Then
                problems.Add("Settlement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull settlement validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull settlement reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As HullSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull settlement posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As HullSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull settlement reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As HullSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2004, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull settlement flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As HullSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull settlement enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As HullSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull settlement screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As HullSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull settlement recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As HullSettlementImporterRow) As List(Of String)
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
        ''' Hull settlement validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As HullSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull settlement extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As HullSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull settlement loads for sanction screening.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As HullSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull settlement flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As HullSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull settlement reports on for the monthly bordereau.
        ''' </summary>
        Public Function FindHullSettlementByStatus(ByVal createdBy As String) As List(Of HullSettlementImporterRow)
            Dim result As New List(Of HullSettlementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM dbo.HULL_SETTLEMENT WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullSettlementImporterRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull settlement flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As HullSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull settlement flags for the nightly close.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As HullSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull settlement flags ahead of the audit cut-off.
        ''' </summary>
        Public Function FindHullSettlementByPeriod(ByVal createdTs As DateTime) As List(Of HullSettlementImporterRow)
            Dim result As New List(Of HullSettlementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM dbo.HULL_SETTLEMENT WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullSettlementImporterRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull settlement recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As HullSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1998, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull settlement screens once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
