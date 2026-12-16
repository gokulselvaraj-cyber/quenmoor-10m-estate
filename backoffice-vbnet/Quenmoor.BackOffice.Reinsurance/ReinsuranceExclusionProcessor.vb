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

    ''' <summary>Reinsurance exclusion record as stored by the back office.</summary>
    Public Class ReinsuranceExclusionProcessorRow
        Public Property ExclusionNo As String
        Public Property ReinsuranceRef As String
        Public Property Remarks As String
        Public Property LienFlag As Boolean
        Public Property TreatyRef As String
        Public Property ContactEmail As String
        Public Property NetAmount As Decimal
        Public Property InsuredName As String
        Public Property GrossWeightKg As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property BrokerRef As String
        Public Property RatePct As Decimal
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Reinsurance exclusion flags ahead of the audit cut-off.
    ''' </summary>
    Public Class ReinsuranceExclusionProcessor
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
        ''' Reinsurance exclusion reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExclusionNo(ByVal rec As ReinsuranceExclusionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceExclusionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 12 Then
                problems.Add("Reinsurance ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ReinsuranceExclusionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ReinsuranceExclusionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ReinsuranceExclusionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ReinsuranceExclusionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ReinsuranceExclusionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ReinsuranceExclusionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As ReinsuranceExclusionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ReinsuranceExclusionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ReinsuranceExclusionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As ReinsuranceExclusionProcessorRow) As List(Of String)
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
        ''' Reinsurance exclusion reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ReinsuranceExclusionProcessorRow) As List(Of String)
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
        ''' Reinsurance exclusion enriches when the surveyor report arrives.
        ''' </summary>
        Public Function FindReinsuranceExclusionByBroker(ByVal remarks As String) As List(Of ReinsuranceExclusionProcessorRow)
            Dim result As New List(Of ReinsuranceExclusionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM dbo.REINSURANCE_EXCLUSION WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceExclusionProcessorRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance exclusion validates for the monthly bordereau.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance exclusion reports on for sanction screening.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance exclusion reverses for the nightly close.
        ''' </summary>
        Public Function FindReinsuranceExclusionByPeriod(ByVal reinsuranceRef As String) As List(Of ReinsuranceExclusionProcessorRow)
            Dim result As New List(Of ReinsuranceExclusionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM dbo.REINSURANCE_EXCLUSION WHERE REINSURANCE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reinsuranceRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceExclusionProcessorRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance exclusion approves for the quarter-end accrual.
        ''' </summary>
        Public Function FindReinsuranceExclusionByKey(ByVal insuredName As String) As List(Of ReinsuranceExclusionProcessorRow)
            Dim result As New List(Of ReinsuranceExclusionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM dbo.REINSURANCE_EXCLUSION WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceExclusionProcessorRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.TreatyRef = rdr.GetString(4)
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
