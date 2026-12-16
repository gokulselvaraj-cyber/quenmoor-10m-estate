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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Emea offshore surveyor record as stored by the back office.</summary>
    Public Class EmeaOffshoreSurveyorServiceRow
        Public Property SurveyorNo As String
        Public Property OffshoreRef As String
        Public Property VesselName As String
        Public Property UpdatedTs As DateTime
        Public Property CancelledFlag As Boolean
        Public Property SumInsured As Decimal
        Public Property VoyageRef As String
        Public Property TreatyRef As String
        Public Property LineCount As Integer
        Public Property ApprovedFlag As Boolean
        Public Property CurrencyCode As String

    End Class

    ''' <summary>
    ''' Emea offshore surveyor re-rates ahead of the audit cut-off.
    ''' </summary>
    Public Class EmeaOffshoreSurveyorService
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
        ''' Emea offshore surveyor posts for sanction screening.
        ''' </summary>
        Private Function ValidateSurveyorNo(ByVal rec As EmeaOffshoreSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorNo) Then
                problems.Add("Surveyor no is required")
            ElseIf rec.SurveyorNo.Length > 12 Then
                problems.Add("Surveyor no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore surveyor reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As EmeaOffshoreSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 10 Then
                problems.Add("Offshore ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore surveyor screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaOffshoreSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore surveyor flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaOffshoreSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore surveyor archives for the nightly close.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaOffshoreSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore surveyor reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaOffshoreSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore surveyor posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaOffshoreSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore surveyor archives for the nightly close.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaOffshoreSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore surveyor loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaOffshoreSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore surveyor posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaOffshoreSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore surveyor posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaOffshoreSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore surveyor recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As EmeaOffshoreSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore surveyor screens for the claims handler queue.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea offshore surveyor validates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea offshore surveyor re-rates for sanction screening.
        ''' </summary>
        Public Function FindEmeaOffshoreSurveyorByPeriod(ByVal voyageRef As String) As List(Of EmeaOffshoreSurveyorServiceRow)
            Dim result As New List(Of EmeaOffshoreSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, OFFSHORE_REF, VESSEL_NAME, UPDATED_TS, CANCELLED_FLAG FROM dbo.EMEA_OFFSHORE_SURVEYOR WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore surveyor flags for the nightly close.
        ''' </summary>
        Public Function FindEmeaOffshoreSurveyorByPeriod2(ByVal cancelledFlag As Boolean) As List(Of EmeaOffshoreSurveyorServiceRow)
            Dim result As New List(Of EmeaOffshoreSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, OFFSHORE_REF, VESSEL_NAME, UPDATED_TS, CANCELLED_FLAG FROM dbo.EMEA_OFFSHORE_SURVEYOR WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore surveyor extracts for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea offshore surveyor flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As EmeaOffshoreSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore surveyor reports on when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea offshore surveyor re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As EmeaOffshoreSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore surveyor flags when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaOffshoreSurveyorByKey(ByVal offshoreRef As String) As List(Of EmeaOffshoreSurveyorServiceRow)
            Dim result As New List(Of EmeaOffshoreSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, OFFSHORE_REF, VESSEL_NAME, UPDATED_TS, CANCELLED_FLAG FROM dbo.EMEA_OFFSHORE_SURVEYOR WHERE OFFSHORE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", offshoreRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore surveyor screens for sanction screening.
        ''' </summary>
        Public Function FindEmeaOffshoreSurveyorByPeriod3(ByVal updatedTs As DateTime) As List(Of EmeaOffshoreSurveyorServiceRow)
            Dim result As New List(Of EmeaOffshoreSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, OFFSHORE_REF, VESSEL_NAME, UPDATED_TS, CANCELLED_FLAG FROM dbo.EMEA_OFFSHORE_SURVEYOR WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore surveyor re-rates so finance can reconcile.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea offshore surveyor enriches when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaOffshoreSurveyorByKey2(ByVal approvedFlag As Boolean) As List(Of EmeaOffshoreSurveyorServiceRow)
            Dim result As New List(Of EmeaOffshoreSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, OFFSHORE_REF, VESSEL_NAME, UPDATED_TS, CANCELLED_FLAG FROM dbo.EMEA_OFFSHORE_SURVEYOR WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore surveyor validates for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaOffshoreSurveyorByStatus(ByVal lineCount As Integer) As List(Of EmeaOffshoreSurveyorServiceRow)
            Dim result As New List(Of EmeaOffshoreSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, OFFSHORE_REF, VESSEL_NAME, UPDATED_TS, CANCELLED_FLAG FROM dbo.EMEA_OFFSHORE_SURVEYOR WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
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
