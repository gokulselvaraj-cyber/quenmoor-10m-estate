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

    ''' <summary>Transit coverage record as stored by the back office.</summary>
    Public Class TransitCoverageProcessorRow
        Public Property CoverageNo As String
        Public Property TransitRef As String
        Public Property Priority As Integer
        Public Property GrossWeightKg As Decimal
        Public Property ExpiryDate As Date
        Public Property VesselName As String
        Public Property ReserveAmount As Decimal
        Public Property SurveyorRef As String
        Public Property ContactEmail As String
        Public Property TreatyRef As String

    End Class

    ''' <summary>
    ''' Transit coverage reverses for the claims handler queue.
    ''' </summary>
    Public Class TransitCoverageProcessor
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
        ''' Transit coverage loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCoverageNo(ByVal rec As TransitCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CoverageNo) Then
                problems.Add("Coverage no is required")
            ElseIf rec.CoverageNo.Length > 12 Then
                problems.Add("Coverage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit coverage screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit coverage enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit coverage enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As TransitCoverageProcessorRow) As List(Of String)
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
        ''' Transit coverage reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As TransitCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1995, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit coverage posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As TransitCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit coverage re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As TransitCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit coverage extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As TransitCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit coverage re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As TransitCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit coverage screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As TransitCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit coverage extracts for sanction screening.
        ''' </summary>
        Public Function FindTransitCoverageByBroker(ByVal reserveAmount As Decimal) As List(Of TransitCoverageProcessorRow)
            Dim result As New List(Of TransitCoverageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, EXPIRY_DATE FROM dbo.TRANSIT_COVERAGE WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCoverageProcessorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit coverage validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As TransitCoverageProcessorRow) As List(Of String)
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
        ''' Transit coverage archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As TransitCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1992, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit coverage loads so finance can reconcile.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit coverage flags ahead of the audit cut-off.
        ''' </summary>
        Public Function FindTransitCoverageByPeriod(ByVal surveyorRef As String) As List(Of TransitCoverageProcessorRow)
            Dim result As New List(Of TransitCoverageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, EXPIRY_DATE FROM dbo.TRANSIT_COVERAGE WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCoverageProcessorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit coverage enriches ahead of the audit cut-off.
        ''' </summary>
        Public Function FindTransitCoverageByBroker2(ByVal reserveAmount As Decimal) As List(Of TransitCoverageProcessorRow)
            Dim result As New List(Of TransitCoverageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, EXPIRY_DATE FROM dbo.TRANSIT_COVERAGE WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCoverageProcessorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit coverage reports on for the nightly close.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Transit coverage loads so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit coverage loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount3(ByVal rec As TransitCoverageProcessorRow) As List(Of String)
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
        ''' Transit coverage enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTransitRef2(ByVal rec As TransitCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit coverage validates for sanction screening.
        ''' </summary>
        Public Function FindTransitCoverageOpen(ByVal reserveAmount As Decimal) As List(Of TransitCoverageProcessorRow)
            Dim result As New List(Of TransitCoverageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, EXPIRY_DATE FROM dbo.TRANSIT_COVERAGE WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCoverageProcessorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit coverage archives after the broker amends the slip.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit coverage reports on for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit coverage reports on for sanction screening.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As TransitCoverageProcessorRow) As List(Of String)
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
        ''' Transit coverage recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function FindTransitCoverageByStatus(ByVal vesselName As String) As List(Of TransitCoverageProcessorRow)
            Dim result As New List(Of TransitCoverageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, EXPIRY_DATE FROM dbo.TRANSIT_COVERAGE WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCoverageProcessorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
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
