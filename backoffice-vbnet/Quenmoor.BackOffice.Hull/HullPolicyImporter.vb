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

    ''' <summary>Hull policy record as stored by the back office.</summary>
    Public Class HullPolicyImporterRow
        Public Property PolicyNo As String
        Public Property HullRef As String
        Public Property VoyageRef As String
        Public Property DeductibleAmount As Decimal
        Public Property UpdatedTs As DateTime
        Public Property ReserveAmount As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property LienFlag As Boolean
        Public Property PortOfLoading As String
        Public Property SumInsured As Decimal
        Public Property LineCount As Integer
        Public Property BrokerRef As String

    End Class

    ''' <summary>
    ''' Hull policy reconciles for the nightly close.
    ''' </summary>
    Public Class HullPolicyImporter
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
        ''' Hull policy flags so finance can reconcile.
        ''' </summary>
        Private Function ValidatePolicyNo(ByVal rec As HullPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PolicyNo) Then
                problems.Add("Policy no is required")
            ElseIf rec.PolicyNo.Length > 12 Then
                problems.Add("Policy no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull policy archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull policy reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As HullPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull policy extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As HullPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull policy reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As HullPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull policy approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As HullPolicyImporterRow) As List(Of String)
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
        ''' Hull policy archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As HullPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull policy allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As HullPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull policy approves for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As HullPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull policy approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As HullPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull policy loads for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As HullPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull policy posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As HullPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull policy re-rates for the nightly close.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull policy reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePolicyNo2(ByVal rec As HullPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PolicyNo) Then
                problems.Add("Policy no is required")
            ElseIf rec.PolicyNo.Length > 12 Then
                problems.Add("Policy no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull policy extracts for the nightly close.
        ''' </summary>
        Public Function FindHullPolicyByBroker(ByVal deductibleAmount As Decimal) As List(Of HullPolicyImporterRow)
            Dim result As New List(Of HullPolicyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM dbo.HULL_POLICY WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullPolicyImporterRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull policy reconciles when the vessel changes flag.
        ''' </summary>
        Public Function FindHullPolicyByStatus(ByVal policyNo As String) As List(Of HullPolicyImporterRow)
            Dim result As New List(Of HullPolicyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM dbo.HULL_POLICY WHERE POLICY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", policyNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullPolicyImporterRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull policy extracts before it reaches the ledger.
        ''' </summary>
        Public Function FindHullPolicyOpen(ByVal sumInsured As Decimal) As List(Of HullPolicyImporterRow)
            Dim result As New List(Of HullPolicyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM dbo.HULL_POLICY WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullPolicyImporterRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull policy reverses for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull policy reverses after the broker amends the slip.
        ''' </summary>
        Public Function FindHullPolicyByBroker2(ByVal lienFlag As Boolean) As List(Of HullPolicyImporterRow)
            Dim result As New List(Of HullPolicyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM dbo.HULL_POLICY WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullPolicyImporterRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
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
