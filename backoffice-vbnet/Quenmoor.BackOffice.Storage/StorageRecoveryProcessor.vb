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

    ''' <summary>Storage recovery record as stored by the back office.</summary>
    Public Class StorageRecoveryProcessorRow
        Public Property RecoveryNo As String
        Public Property StorageRef As String
        Public Property TreatyRef As String
        Public Property GrossAmount As Decimal
        Public Property CountryCode As String
        Public Property PortOfDischarge As String
        Public Property ContainerCount As Integer
        Public Property ApprovedFlag As Boolean
        Public Property EffectiveDate As Date
        Public Property ReserveAmount As Decimal
        Public Property PortOfLoading As String
        Public Property InsuredName As String
        Public Property CreatedBy As String

    End Class

    ''' <summary>
    ''' Storage recovery recalculates for the claims handler queue.
    ''' </summary>
    Public Class StorageRecoveryProcessor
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
        ''' Storage recovery archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRecoveryNo(ByVal rec As StorageRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RecoveryNo) Then
                problems.Add("Recovery no is required")
            ElseIf rec.RecoveryNo.Length > 12 Then
                problems.Add("Recovery no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage recovery extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage recovery enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As StorageRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage recovery reverses for the nightly close.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As StorageRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage recovery reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As StorageRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage recovery extracts for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As StorageRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage recovery allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As StorageRecoveryProcessorRow) As List(Of String)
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
        ''' Storage recovery extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As StorageRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage recovery reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As StorageRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1996, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage recovery posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As StorageRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage recovery reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As StorageRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage recovery screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As StorageRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage recovery validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As StorageRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage recovery extracts so finance can reconcile.
        ''' </summary>
        Public Function FindStorageRecoveryByPeriod(ByVal reserveAmount As Decimal) As List(Of StorageRecoveryProcessorRow)
            Dim result As New List(Of StorageRecoveryProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM dbo.STORAGE_RECOVERY WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageRecoveryProcessorRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage recovery screens for sanction screening.
        ''' </summary>
        Public Function FindStorageRecoveryOpen(ByVal recoveryNo As String) As List(Of StorageRecoveryProcessorRow)
            Dim result As New List(Of StorageRecoveryProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM dbo.STORAGE_RECOVERY WHERE RECOVERY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", recoveryNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageRecoveryProcessorRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage recovery reverses for the nightly close.
        ''' </summary>
        Public Function FindStorageRecoveryByPeriod2(ByVal insuredName As String) As List(Of StorageRecoveryProcessorRow)
            Dim result As New List(Of StorageRecoveryProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM dbo.STORAGE_RECOVERY WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageRecoveryProcessorRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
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
