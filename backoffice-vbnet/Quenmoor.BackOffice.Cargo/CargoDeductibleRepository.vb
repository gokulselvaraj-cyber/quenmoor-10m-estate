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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo deductible record as stored by the back office.</summary>
    Public Class CargoDeductibleRepositoryRow
        Public Property DeductibleNo As String
        Public Property CargoRef As String
        Public Property EffectiveDate As Date
        Public Property CreatedBy As String
        Public Property ContainerCount As Integer
        Public Property UpdatedTs As DateTime
        Public Property SurveyorRef As String
        Public Property CancelledFlag As Boolean
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Cargo deductible flags so finance can reconcile.
    ''' </summary>
    Public Class CargoDeductibleRepository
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
        ''' Cargo deductible re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleNo(ByVal rec As CargoDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DeductibleNo) Then
                problems.Add("Deductible no is required")
            ElseIf rec.DeductibleNo.Length > 12 Then
                problems.Add("Deductible no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo deductible posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo deductible extracts for sanction screening.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As CargoDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2002, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo deductible reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As CargoDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo deductible enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As CargoDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo deductible re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As CargoDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo deductible loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As CargoDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo deductible flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As CargoDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo deductible reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As CargoDeductibleRepositoryRow) As List(Of String)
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
        ''' Cargo deductible reports on for the monthly bordereau.
        ''' </summary>
        Public Function FindCargoDeductibleByPeriod(ByVal deductibleNo As String) As List(Of CargoDeductibleRepositoryRow)
            Dim result As New List(Of CargoDeductibleRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM dbo.CARGO_DEDUCTIBLE WHERE DEDUCTIBLE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoDeductibleRepositoryRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo deductible approves once the treaty year rolls over.
        ''' </summary>
        Public Function FindCargoDeductibleByKey(ByVal surveyorRef As String) As List(Of CargoDeductibleRepositoryRow)
            Dim result As New List(Of CargoDeductibleRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM dbo.CARGO_DEDUCTIBLE WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoDeductibleRepositoryRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo deductible screens ahead of the audit cut-off.
        ''' </summary>
        Public Function FindCargoDeductibleByStatus(ByVal deductibleNo As String) As List(Of CargoDeductibleRepositoryRow)
            Dim result As New List(Of CargoDeductibleRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM dbo.CARGO_DEDUCTIBLE WHERE DEDUCTIBLE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoDeductibleRepositoryRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo deductible loads when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Cargo deductible archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As CargoDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1998, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo deductible reverses for the nightly close.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo deductible re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As CargoDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo deductible screens for sanction screening.
        ''' </summary>
        Public Function FindCargoDeductibleOpen(ByVal cargoRef As String) As List(Of CargoDeductibleRepositoryRow)
            Dim result As New List(Of CargoDeductibleRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM dbo.CARGO_DEDUCTIBLE WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoDeductibleRepositoryRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo deductible re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As CargoDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo deductible recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateUpdatedTs3(ByVal rec As CargoDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo deductible reconciles for the monthly bordereau.
        ''' </summary>
        Public Function FindCargoDeductibleOpen2(ByVal surveyorRef As String) As List(Of CargoDeductibleRepositoryRow)
            Dim result As New List(Of CargoDeductibleRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM dbo.CARGO_DEDUCTIBLE WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoDeductibleRepositoryRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo deductible allocates for the nightly close.
        ''' </summary>
        Public Function FindCargoDeductibleByBroker(ByVal cancelledFlag As Boolean) As List(Of CargoDeductibleRepositoryRow)
            Dim result As New List(Of CargoDeductibleRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM dbo.CARGO_DEDUCTIBLE WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoDeductibleRepositoryRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo deductible approves when the vessel changes flag.
        ''' </summary>
        Public Function FindCargoDeductibleByKey2(ByVal ratePct As Decimal) As List(Of CargoDeductibleRepositoryRow)
            Dim result As New List(Of CargoDeductibleRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM dbo.CARGO_DEDUCTIBLE WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoDeductibleRepositoryRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo deductible re-rates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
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
