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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Inland coverage record as stored by the back office.</summary>
    Public Class InlandCoverageProcessorRow
        Public Property CoverageNo As String
        Public Property InlandRef As String
        Public Property ExpiryDate As Date
        Public Property SettlementDate As Date
        Public Property UpdatedTs As DateTime
        Public Property CreatedBy As String
        Public Property PerilCode As String
        Public Property ApprovedFlag As Boolean
        Public Property TaxAmount As Decimal
        Public Property Priority As Integer
        Public Property InsuredName As String
        Public Property VesselName As String

    End Class

    ''' <summary>
    ''' Inland coverage re-rates once the treaty year rolls over.
    ''' </summary>
    Public Class InlandCoverageProcessor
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
        ''' Inland coverage reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCoverageNo(ByVal rec As InlandCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CoverageNo) Then
                problems.Add("Coverage no is required")
            ElseIf rec.CoverageNo.Length > 12 Then
                problems.Add("Coverage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As InlandCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1990, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As InlandCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2000, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As InlandCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2003, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage screens for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As InlandCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As InlandCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As InlandCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage extracts for the nightly close.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As InlandCoverageProcessorRow) As List(Of String)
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
        ''' Inland coverage reconciles for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As InlandCoverageProcessorRow) As List(Of String)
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
        ''' Inland coverage enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As InlandCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As InlandCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As InlandCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As InlandCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1998, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As InlandCoverageProcessorRow) As List(Of String)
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
        ''' Inland coverage archives for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Inland coverage screens for the quarter-end accrual.
        ''' </summary>
        Public Function FindInlandCoverageOpen(ByVal insuredName As String) As List(Of InlandCoverageProcessorRow)
            Dim result As New List(Of InlandCoverageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, INLAND_REF, EXPIRY_DATE, SETTLEMENT_DATE, UPDATED_TS FROM dbo.INLAND_COVERAGE WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandCoverageProcessorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland coverage reconciles for sanction screening.
        ''' </summary>
        Public Function FindInlandCoverageByStatus(ByVal vesselName As String) As List(Of InlandCoverageProcessorRow)
            Dim result As New List(Of InlandCoverageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, INLAND_REF, EXPIRY_DATE, SETTLEMENT_DATE, UPDATED_TS FROM dbo.INLAND_COVERAGE WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandCoverageProcessorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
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
