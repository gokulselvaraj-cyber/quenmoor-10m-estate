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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Liability certificate record as stored by the back office.</summary>
    Public Class LiabilityCertificateCalculatorRow
        Public Property CertificateNo As String
        Public Property LiabilityRef As String
        Public Property StatusCode As String
        Public Property DeductibleAmount As Decimal
        Public Property TreatyRef As String
        Public Property BrokerRef As String
        Public Property Priority As Integer
        Public Property VesselName As String
        Public Property EffectiveDate As Date
        Public Property CreatedBy As String
        Public Property ContainerCount As Integer

    End Class

    ''' <summary>
    ''' Liability certificate reconciles for sanction screening.
    ''' </summary>
    Public Class LiabilityCertificateCalculator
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
        ''' Liability certificate enriches for sanction screening.
        ''' </summary>
        Private Function ValidateCertificateNo(ByVal rec As LiabilityCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CertificateNo) Then
                problems.Add("Certificate no is required")
            ElseIf rec.CertificateNo.Length > 12 Then
                problems.Add("Certificate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability certificate loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability certificate reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As LiabilityCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability certificate validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As LiabilityCertificateCalculatorRow) As List(Of String)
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
        ''' Liability certificate posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As LiabilityCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability certificate validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As LiabilityCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability certificate validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As LiabilityCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability certificate reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As LiabilityCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability certificate posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As LiabilityCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2000, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability certificate flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As LiabilityCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability certificate flags for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As LiabilityCertificateCalculatorRow) As List(Of String)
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
        ''' Liability certificate archives so finance can reconcile.
        ''' </summary>
        Public Function FindLiabilityCertificateOpen(ByVal treatyRef As String) As List(Of LiabilityCertificateCalculatorRow)
            Dim result As New List(Of LiabilityCertificateCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM dbo.LIABILITY_CERTIFICATE WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityCertificateCalculatorRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability certificate posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As LiabilityCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability certificate enriches for sanction screening.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability certificate posts for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As LiabilityCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability certificate recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability certificate screens when the surveyor report arrives.
        ''' </summary>
        Public Function FindLiabilityCertificateByStatus(ByVal treatyRef As String) As List(Of LiabilityCertificateCalculatorRow)
            Dim result As New List(Of LiabilityCertificateCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM dbo.LIABILITY_CERTIFICATE WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityCertificateCalculatorRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability certificate loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedBy3(ByVal rec As LiabilityCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability certificate loads for the quarter-end accrual.
        ''' </summary>
        Public Function FindLiabilityCertificateByBroker(ByVal createdBy As String) As List(Of LiabilityCertificateCalculatorRow)
            Dim result As New List(Of LiabilityCertificateCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM dbo.LIABILITY_CERTIFICATE WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityCertificateCalculatorRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability certificate reconciles once the treaty year rolls over.
        ''' </summary>
        Public Function FindLiabilityCertificateByBroker2(ByVal treatyRef As String) As List(Of LiabilityCertificateCalculatorRow)
            Dim result As New List(Of LiabilityCertificateCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM dbo.LIABILITY_CERTIFICATE WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityCertificateCalculatorRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability certificate screens ahead of the audit cut-off.
        ''' </summary>
        Public Function FindLiabilityCertificateByBroker3(ByVal effectiveDate As Date) As List(Of LiabilityCertificateCalculatorRow)
            Dim result As New List(Of LiabilityCertificateCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM dbo.LIABILITY_CERTIFICATE WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityCertificateCalculatorRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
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
