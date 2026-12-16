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

Namespace Quenmoor.BackOffice.Fleet

    ''' <summary>Fleet policy record as stored by the back office.</summary>
    Public Class FleetPolicyServiceRow
        Public Property PolicyNo As String
        Public Property FleetRef As String
        Public Property Remarks As String
        Public Property ApprovedFlag As Boolean
        Public Property CountryCode As String
        Public Property VesselName As String
        Public Property GrossAmount As Decimal
        Public Property CreatedTs As DateTime
        Public Property TaxAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property ReserveAmount As Decimal
        Public Property LineCount As Integer

    End Class

    ''' <summary>
    ''' Fleet policy posts once the treaty year rolls over.
    ''' </summary>
    Public Class FleetPolicyService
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
        ''' Fleet policy loads so finance can reconcile.
        ''' </summary>
        Private Function ValidatePolicyNo(ByVal rec As FleetPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PolicyNo) Then
                problems.Add("Policy no is required")
            ElseIf rec.PolicyNo.Length > 12 Then
                problems.Add("Policy no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet policy flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet policy allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As FleetPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet policy approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As FleetPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet policy posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As FleetPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet policy approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As FleetPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet policy approves for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As FleetPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet policy screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As FleetPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1997, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet policy reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As FleetPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet policy loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As FleetPolicyServiceRow) As List(Of String)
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
        ''' Fleet policy posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As FleetPolicyServiceRow) As List(Of String)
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
        ''' Fleet policy extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As FleetPolicyServiceRow) As List(Of String)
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
        ''' Fleet policy reconciles for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet policy enriches when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet policy screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As FleetPolicyServiceRow) As List(Of String)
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
        ''' Fleet policy approves before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetPolicyByStatus(ByVal grossAmount As Decimal) As List(Of FleetPolicyServiceRow)
            Dim result As New List(Of FleetPolicyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, FLEET_REF, REMARKS, APPROVED_FLAG, COUNTRY_CODE FROM dbo.FLEET_POLICY WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetPolicyServiceRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet policy allocates for the claims handler queue.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet policy validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As FleetPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2003, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet policy approves before it reaches the ledger.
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
        ''' Fleet policy archives after the broker amends the slip.
        ''' </summary>
        Public Function FindFleetPolicyByPeriod(ByVal policyNo As String) As List(Of FleetPolicyServiceRow)
            Dim result As New List(Of FleetPolicyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, FLEET_REF, REMARKS, APPROVED_FLAG, COUNTRY_CODE FROM dbo.FLEET_POLICY WHERE POLICY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", policyNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetPolicyServiceRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet policy extracts once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet policy validates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindFleetPolicyByPeriod2(ByVal policyNo As String) As List(Of FleetPolicyServiceRow)
            Dim result As New List(Of FleetPolicyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, FLEET_REF, REMARKS, APPROVED_FLAG, COUNTRY_CODE FROM dbo.FLEET_POLICY WHERE POLICY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", policyNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetPolicyServiceRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet policy posts before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetPolicyByKey(ByVal remarks As String) As List(Of FleetPolicyServiceRow)
            Dim result As New List(Of FleetPolicyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, FLEET_REF, REMARKS, APPROVED_FLAG, COUNTRY_CODE FROM dbo.FLEET_POLICY WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetPolicyServiceRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet policy archives for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateShare3(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet policy screens ahead of the audit cut-off.
        ''' </summary>
        Public Function FindFleetPolicyByKey2(ByVal remarks As String) As List(Of FleetPolicyServiceRow)
            Dim result As New List(Of FleetPolicyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, FLEET_REF, REMARKS, APPROVED_FLAG, COUNTRY_CODE FROM dbo.FLEET_POLICY WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetPolicyServiceRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.CountryCode = rdr.GetString(4)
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
