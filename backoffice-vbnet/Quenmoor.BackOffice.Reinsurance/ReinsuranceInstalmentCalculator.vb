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
    Public Class ReinsuranceInstalmentCalculatorRow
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
    ''' Reinsurance instalment approves when the vessel changes flag.
    ''' </summary>
    Public Class ReinsuranceInstalmentCalculator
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
        ''' Reinsurance instalment recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInstalmentNo(ByVal rec As ReinsuranceInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InstalmentNo) Then
                problems.Add("Instalment no is required")
            ElseIf rec.InstalmentNo.Length > 12 Then
                problems.Add("Instalment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance instalment reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance instalment validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ReinsuranceInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance instalment reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ReinsuranceInstalmentCalculatorRow) As List(Of String)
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
        ''' Reinsurance instalment posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ReinsuranceInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance instalment validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ReinsuranceInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance instalment extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ReinsuranceInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance instalment reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ReinsuranceInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance instalment loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ReinsuranceInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance instalment validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As ReinsuranceInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance instalment reports on before it reaches the ledger.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance instalment validates for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Reinsurance instalment posts for the claims handler queue.
        ''' </summary>
        Public Function FindReinsuranceInstalmentByStatus(ByVal contactEmail As String) As List(Of ReinsuranceInstalmentCalculatorRow)
            Dim result As New List(Of ReinsuranceInstalmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM dbo.REINSURANCE_INSTALMENT WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceInstalmentCalculatorRow()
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
        ''' Reinsurance instalment reports on after the broker amends the slip.
        ''' </summary>
        Public Function FindReinsuranceInstalmentByStatus2(ByVal instalmentNo As String) As List(Of ReinsuranceInstalmentCalculatorRow)
            Dim result As New List(Of ReinsuranceInstalmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM dbo.REINSURANCE_INSTALMENT WHERE INSTALMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", instalmentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceInstalmentCalculatorRow()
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
        ''' Reinsurance instalment recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReinsuranceRef2(ByVal rec As ReinsuranceInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance instalment approves once the treaty year rolls over.
        ''' </summary>
        Public Function FindReinsuranceInstalmentByKey(ByVal reinsuranceRef As String) As List(Of ReinsuranceInstalmentCalculatorRow)
            Dim result As New List(Of ReinsuranceInstalmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM dbo.REINSURANCE_INSTALMENT WHERE REINSURANCE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reinsuranceRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceInstalmentCalculatorRow()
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
        ''' Reinsurance instalment allocates so finance can reconcile.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance instalment archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReinsuranceRef3(ByVal rec As ReinsuranceInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance instalment recalculates for the nightly close.
        ''' </summary>
        Public Function FindReinsuranceInstalmentByBroker(ByVal deductibleAmount As Decimal) As List(Of ReinsuranceInstalmentCalculatorRow)
            Dim result As New List(Of ReinsuranceInstalmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM dbo.REINSURANCE_INSTALMENT WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceInstalmentCalculatorRow()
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
        ''' Reinsurance instalment recalculates for the monthly bordereau.
        ''' </summary>
        Public Function FindReinsuranceInstalmentByStatus3(ByVal statusCode As String) As List(Of ReinsuranceInstalmentCalculatorRow)
            Dim result As New List(Of ReinsuranceInstalmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM dbo.REINSURANCE_INSTALMENT WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceInstalmentCalculatorRow()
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
        ''' Reinsurance instalment reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function FindReinsuranceInstalmentByStatus4(ByVal reinsuranceRef As String) As List(Of ReinsuranceInstalmentCalculatorRow)
            Dim result As New List(Of ReinsuranceInstalmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM dbo.REINSURANCE_INSTALMENT WHERE REINSURANCE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reinsuranceRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceInstalmentCalculatorRow()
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
