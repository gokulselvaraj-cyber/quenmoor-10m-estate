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
    Public Class ReinsuranceExclusionServiceRow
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
    ''' Reinsurance exclusion enriches once the treaty year rolls over.
    ''' </summary>
    Public Class ReinsuranceExclusionService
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
        ''' Reinsurance exclusion reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateExclusionNo(ByVal rec As ReinsuranceExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion allocates for the nightly close.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 12 Then
                problems.Add("Reinsurance ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ReinsuranceExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion extracts for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ReinsuranceExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ReinsuranceExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ReinsuranceExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion reports on for the nightly close.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ReinsuranceExclusionServiceRow) As List(Of String)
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
        ''' Reinsurance exclusion reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ReinsuranceExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As ReinsuranceExclusionServiceRow) As List(Of String)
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
        ''' Reinsurance exclusion posts for the nightly close.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ReinsuranceExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ReinsuranceExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As ReinsuranceExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ReinsuranceExclusionServiceRow) As List(Of String)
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
        ''' Reinsurance exclusion recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As ReinsuranceExclusionServiceRow) As List(Of String)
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
        ''' Reinsurance exclusion re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function FindReinsuranceExclusionByPeriod(ByVal reinsuranceRef As String) As List(Of ReinsuranceExclusionServiceRow)
            Dim result As New List(Of ReinsuranceExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM dbo.REINSURANCE_EXCLUSION WHERE REINSURANCE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reinsuranceRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceExclusionServiceRow()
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
        ''' Reinsurance exclusion enriches for the monthly bordereau.
        ''' </summary>
        Public Function FindReinsuranceExclusionByKey(ByVal reserveAmount As Decimal) As List(Of ReinsuranceExclusionServiceRow)
            Dim result As New List(Of ReinsuranceExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM dbo.REINSURANCE_EXCLUSION WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceExclusionServiceRow()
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
        ''' Reinsurance exclusion loads for the nightly close.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As ReinsuranceExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As ReinsuranceExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As ReinsuranceExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion extracts for the nightly close.
        ''' </summary>
        Public Function FindReinsuranceExclusionByBroker(ByVal netAmount As Decimal) As List(Of ReinsuranceExclusionServiceRow)
            Dim result As New List(Of ReinsuranceExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM dbo.REINSURANCE_EXCLUSION WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceExclusionServiceRow()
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
        ''' Reinsurance exclusion posts for the nightly close.
        ''' </summary>
        Private Function ValidateExclusionNo2(ByVal rec As ReinsuranceExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exclusion reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance exclusion posts for the quarter-end accrual.
        ''' </summary>
        Public Function FindReinsuranceExclusionByKey2(ByVal treatyRef As String) As List(Of ReinsuranceExclusionServiceRow)
            Dim result As New List(Of ReinsuranceExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM dbo.REINSURANCE_EXCLUSION WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceExclusionServiceRow()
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
        ''' Reinsurance exclusion flags ahead of the audit cut-off.
        ''' </summary>
        Public Function FindReinsuranceExclusionByKey3(ByVal contactEmail As String) As List(Of ReinsuranceExclusionServiceRow)
            Dim result As New List(Of ReinsuranceExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM dbo.REINSURANCE_EXCLUSION WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceExclusionServiceRow()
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
