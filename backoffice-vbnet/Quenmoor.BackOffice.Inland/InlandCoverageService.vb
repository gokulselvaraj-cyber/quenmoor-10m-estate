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
    Public Class InlandCoverageServiceRow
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
    ''' Inland coverage validates for the monthly bordereau.
    ''' </summary>
    Public Class InlandCoverageService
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
        ''' Inland coverage screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCoverageNo(ByVal rec As InlandCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CoverageNo) Then
                problems.Add("Coverage no is required")
            ElseIf rec.CoverageNo.Length > 12 Then
                problems.Add("Coverage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As InlandCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1995, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage allocates for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As InlandCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2002, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As InlandCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2009, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As InlandCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As InlandCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage loads for the nightly close.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As InlandCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As InlandCoverageServiceRow) As List(Of String)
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
        ''' Inland coverage re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As InlandCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As InlandCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage reports on for sanction screening.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As InlandCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage reverses for the claims handler queue.
        ''' </summary>
        Public Function FindInlandCoverageByStatus(ByVal updatedTs As DateTime) As List(Of InlandCoverageServiceRow)
            Dim result As New List(Of InlandCoverageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, INLAND_REF, EXPIRY_DATE, SETTLEMENT_DATE, UPDATED_TS FROM dbo.INLAND_COVERAGE WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandCoverageServiceRow()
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
        ''' Inland coverage flags for sanction screening.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland coverage reports on for the nightly close.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Inland coverage recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As InlandCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As InlandCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage allocates for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As InlandCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2010, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland coverage re-rates after the broker amends the slip.
        ''' </summary>
        Public Function FindInlandCoverageByStatus2(ByVal coverageNo As String) As List(Of InlandCoverageServiceRow)
            Dim result As New List(Of InlandCoverageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, INLAND_REF, EXPIRY_DATE, SETTLEMENT_DATE, UPDATED_TS FROM dbo.INLAND_COVERAGE WHERE COVERAGE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", coverageNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandCoverageServiceRow()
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
        ''' Inland coverage archives for the claims handler queue.
        ''' </summary>
        Public Function FindInlandCoverageByStatus3(ByVal approvedFlag As Boolean) As List(Of InlandCoverageServiceRow)
            Dim result As New List(Of InlandCoverageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, INLAND_REF, EXPIRY_DATE, SETTLEMENT_DATE, UPDATED_TS FROM dbo.INLAND_COVERAGE WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandCoverageServiceRow()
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
        ''' Inland coverage loads for the claims handler queue.
        ''' </summary>
        Public Function FindInlandCoverageByKey(ByVal taxAmount As Decimal) As List(Of InlandCoverageServiceRow)
            Dim result As New List(Of InlandCoverageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, INLAND_REF, EXPIRY_DATE, SETTLEMENT_DATE, UPDATED_TS FROM dbo.INLAND_COVERAGE WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandCoverageServiceRow()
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
