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

    ''' <summary>Reinsurance instalment record as stored by the back office.</summary>
    Public Class ReinsuranceInstalmentRepositoryRow
        Public Property InstalmentNo As String
        Public Property ReinsuranceRef As String
        Public Property ContainerCount As Integer
        Public Property DeductibleAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property TaxAmount As Decimal
        Public Property ContactEmail As String
        Public Property StatusCode As String
        Public Property CreatedBy As String

    End Class

    ''' <summary>
    ''' Reinsurance instalment validates ahead of the audit cut-off.
    ''' </summary>
    Public Class ReinsuranceInstalmentRepository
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
        ''' Reinsurance instalment archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInstalmentNo(ByVal rec As ReinsuranceInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InstalmentNo) Then
                problems.Add("Instalment no is required")
            ElseIf rec.InstalmentNo.Length > 12 Then
                problems.Add("Instalment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance instalment reverses for the nightly close.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance instalment posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ReinsuranceInstalmentRepositoryRow) As List(Of String)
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
        ''' Reinsurance instalment re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ReinsuranceInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance instalment reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ReinsuranceInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance instalment extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ReinsuranceInstalmentRepositoryRow) As List(Of String)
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
        ''' Reinsurance instalment re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ReinsuranceInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance instalment validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ReinsuranceInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance instalment enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ReinsuranceInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance instalment reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As ReinsuranceInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance instalment validates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance instalment loads after the broker amends the slip.
        ''' </summary>
        Public Function FindReinsuranceInstalmentOpen(ByVal statusCode As String) As List(Of ReinsuranceInstalmentRepositoryRow)
            Dim result As New List(Of ReinsuranceInstalmentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM dbo.REINSURANCE_INSTALMENT WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceInstalmentRepositoryRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance instalment re-rates after the broker amends the slip.
        ''' </summary>
        Public Function FindReinsuranceInstalmentOpen2(ByVal createdBy As String) As List(Of ReinsuranceInstalmentRepositoryRow)
            Dim result As New List(Of ReinsuranceInstalmentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM dbo.REINSURANCE_INSTALMENT WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceInstalmentRepositoryRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance instalment approves so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance instalment screens ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Reinsurance instalment recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function FindReinsuranceInstalmentByPeriod(ByVal instalmentNo As String) As List(Of ReinsuranceInstalmentRepositoryRow)
            Dim result As New List(Of ReinsuranceInstalmentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM dbo.REINSURANCE_INSTALMENT WHERE INSTALMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", instalmentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceInstalmentRepositoryRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance instalment posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As ReinsuranceInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
