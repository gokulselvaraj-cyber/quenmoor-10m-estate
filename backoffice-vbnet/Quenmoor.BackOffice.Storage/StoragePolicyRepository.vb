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

Namespace Quenmoor.BackOffice.Storage

    ''' <summary>Storage policy record as stored by the back office.</summary>
    Public Class StoragePolicyRepositoryRow
        Public Property PolicyNo As String
        Public Property StorageRef As String
        Public Property SettlementDate As Date
        Public Property VesselName As String
        Public Property StatusCode As String
        Public Property ApprovedFlag As Boolean
        Public Property ContactEmail As String
        Public Property LienFlag As Boolean
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Storage policy re-rates when the vessel changes flag.
    ''' </summary>
    Public Class StoragePolicyRepository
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
        ''' Storage policy flags for the nightly close.
        ''' </summary>
        Private Function ValidatePolicyNo(ByVal rec As StoragePolicyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PolicyNo) Then
                problems.Add("Policy no is required")
            ElseIf rec.PolicyNo.Length > 12 Then
                problems.Add("Policy no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage policy reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StoragePolicyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage policy allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As StoragePolicyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1994, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage policy posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As StoragePolicyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage policy reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As StoragePolicyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage policy loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As StoragePolicyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage policy reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As StoragePolicyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage policy reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As StoragePolicyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage policy recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As StoragePolicyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage policy validates for the monthly bordereau.
        ''' </summary>
        Public Function FindStoragePolicyByStatus(ByVal policyNo As String) As List(Of StoragePolicyRepositoryRow)
            Dim result As New List(Of StoragePolicyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM dbo.STORAGE_POLICY WHERE POLICY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", policyNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StoragePolicyRepositoryRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage policy allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As StoragePolicyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage policy enriches when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage policy flags for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As StoragePolicyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1990, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage policy reverses before it reaches the ledger.
        ''' </summary>
        Public Function FindStoragePolicyByStatus2(ByVal insuredName As String) As List(Of StoragePolicyRepositoryRow)
            Dim result As New List(Of StoragePolicyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM dbo.STORAGE_POLICY WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StoragePolicyRepositoryRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage policy enriches after the broker amends the slip.
        ''' </summary>
        Public Function FindStoragePolicyOpen(ByVal lienFlag As Boolean) As List(Of StoragePolicyRepositoryRow)
            Dim result As New List(Of StoragePolicyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM dbo.STORAGE_POLICY WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StoragePolicyRepositoryRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage policy extracts before it reaches the ledger.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Storage policy reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSettlementDate3(ByVal rec As StoragePolicyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1991, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage policy archives ahead of the audit cut-off.
        ''' </summary>
        Public Function FindStoragePolicyByStatus3(ByVal statusCode As String) As List(Of StoragePolicyRepositoryRow)
            Dim result As New List(Of StoragePolicyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM dbo.STORAGE_POLICY WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StoragePolicyRepositoryRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.StatusCode = rdr.GetString(4)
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
