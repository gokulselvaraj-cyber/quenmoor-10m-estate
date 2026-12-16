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

Namespace Quenmoor.BackOffice.Project

    ''' <summary>Emea project cancellation record as stored by the back office.</summary>
    Public Class EmeaProjectCancellationServiceRow
        Public Property CancellationNo As String
        Public Property ProjectRef As String
        Public Property CargoClass As String
        Public Property LienFlag As Boolean
        Public Property CreatedBy As String
        Public Property ApprovedFlag As Boolean
        Public Property NetAmount As Decimal
        Public Property SurveyorRef As String
        Public Property SettlementDate As Date
        Public Property PortOfDischarge As String
        Public Property TreatyRef As String
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Emea project cancellation approves ahead of the audit cut-off.
    ''' </summary>
    Public Class EmeaProjectCancellationService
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
        ''' Emea project cancellation reverses for sanction screening.
        ''' </summary>
        Private Function ValidateCancellationNo(ByVal rec As EmeaProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CancellationNo) Then
                problems.Add("Cancellation no is required")
            ElseIf rec.CancellationNo.Length > 12 Then
                problems.Add("Cancellation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project cancellation extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As EmeaProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project cancellation extracts for the nightly close.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project cancellation allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea project cancellation posts for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project cancellation flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea project cancellation reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaProjectCancellationServiceRow) As List(Of String)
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
        ''' Emea project cancellation archives for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project cancellation reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2010, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project cancellation posts for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project cancellation validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project cancellation allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project cancellation archives for the nightly close.
        ''' </summary>
        Public Function FindEmeaProjectCancellationByBroker(ByVal settlementDate As Date) As List(Of EmeaProjectCancellationServiceRow)
            Dim result As New List(Of EmeaProjectCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, PROJECT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_BY FROM dbo.EMEA_PROJECT_CANCELLATION WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project cancellation recalculates so finance can reconcile.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea project cancellation enriches for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaProjectCancellationByBroker2(ByVal cancellationNo As String) As List(Of EmeaProjectCancellationServiceRow)
            Dim result As New List(Of EmeaProjectCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, PROJECT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_BY FROM dbo.EMEA_PROJECT_CANCELLATION WHERE CANCELLATION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancellationNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project cancellation screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As EmeaProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project cancellation extracts for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaProjectCancellationByPeriod(ByVal treatyRef As String) As List(Of EmeaProjectCancellationServiceRow)
            Dim result As New List(Of EmeaProjectCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, PROJECT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_BY FROM dbo.EMEA_PROJECT_CANCELLATION WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project cancellation reconciles for the nightly close.
        ''' </summary>
        Public Function FindEmeaProjectCancellationByPeriod2(ByVal createdBy As String) As List(Of EmeaProjectCancellationServiceRow)
            Dim result As New List(Of EmeaProjectCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, PROJECT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_BY FROM dbo.EMEA_PROJECT_CANCELLATION WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project cancellation approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As EmeaProjectCancellationServiceRow) As List(Of String)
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
        ''' Emea project cancellation posts when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaProjectCancellationByPeriod3(ByVal projectRef As String) As List(Of EmeaProjectCancellationServiceRow)
            Dim result As New List(Of EmeaProjectCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, PROJECT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_BY FROM dbo.EMEA_PROJECT_CANCELLATION WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project cancellation screens for sanction screening.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea project cancellation flags for sanction screening.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea project cancellation loads so finance can reconcile.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea project cancellation loads when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaProjectCancellationByStatus(ByVal lienFlag As Boolean) As List(Of EmeaProjectCancellationServiceRow)
            Dim result As New List(Of EmeaProjectCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, PROJECT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_BY FROM dbo.EMEA_PROJECT_CANCELLATION WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CreatedBy = rdr.GetString(4)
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
