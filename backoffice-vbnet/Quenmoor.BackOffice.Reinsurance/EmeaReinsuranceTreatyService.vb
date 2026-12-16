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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Emea reinsurance treaty record as stored by the back office.</summary>
    Public Class EmeaReinsuranceTreatyServiceRow
        Public Property TreatyNo As String
        Public Property ReinsuranceRef As String
        Public Property ApprovedFlag As Boolean
        Public Property UpdatedTs As DateTime
        Public Property EffectiveDate As Date
        Public Property StatusCode As String
        Public Property InsuredName As String
        Public Property CreatedTs As DateTime
        Public Property Priority As Integer
        Public Property VesselName As String
        Public Property LienFlag As Boolean
        Public Property SurveyorRef As String
        Public Property CurrencyCode As String
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea reinsurance treaty allocates for the nightly close.
    ''' </summary>
    Public Class EmeaReinsuranceTreatyService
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
        ''' Emea reinsurance treaty approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyNo(ByVal rec As EmeaReinsuranceTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyNo) Then
                problems.Add("Treaty no is required")
            ElseIf rec.TreatyNo.Length > 12 Then
                problems.Add("Treaty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance treaty reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As EmeaReinsuranceTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance treaty screens for sanction screening.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaReinsuranceTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance treaty enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaReinsuranceTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1992, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance treaty screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaReinsuranceTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1994, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance treaty reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaReinsuranceTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance treaty screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaReinsuranceTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance treaty extracts for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaReinsuranceTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2009, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance treaty recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaReinsuranceTreatyServiceRow) As List(Of String)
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
        ''' Emea reinsurance treaty loads for sanction screening.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaReinsuranceTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance treaty enriches for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaReinsuranceTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance treaty archives for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaReinsuranceTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance treaty screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaReinsuranceTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance treaty archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaReinsuranceTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance treaty extracts ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea reinsurance treaty allocates for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaReinsuranceTreatyOpen(ByVal updatedTs As DateTime) As List(Of EmeaReinsuranceTreatyServiceRow)
            Dim result As New List(Of EmeaReinsuranceTreatyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, REINSURANCE_REF, APPROVED_FLAG, UPDATED_TS, EFFECTIVE_DATE FROM dbo.EMEA_REINSURANCE_TREATY WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaReinsuranceTreatyServiceRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea reinsurance treaty flags for the monthly bordereau.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea reinsurance treaty recalculates for sanction screening.
        ''' </summary>
        Public Function FindEmeaReinsuranceTreatyByPeriod(ByVal updatedTs As DateTime) As List(Of EmeaReinsuranceTreatyServiceRow)
            Dim result As New List(Of EmeaReinsuranceTreatyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, REINSURANCE_REF, APPROVED_FLAG, UPDATED_TS, EFFECTIVE_DATE FROM dbo.EMEA_REINSURANCE_TREATY WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaReinsuranceTreatyServiceRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea reinsurance treaty reverses for sanction screening.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As EmeaReinsuranceTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
