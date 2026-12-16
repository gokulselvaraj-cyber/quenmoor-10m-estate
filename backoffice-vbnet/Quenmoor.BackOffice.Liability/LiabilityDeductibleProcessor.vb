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

    ''' <summary>Liability deductible record as stored by the back office.</summary>
    Public Class LiabilityDeductibleProcessorRow
        Public Property DeductibleNo As String
        Public Property LiabilityRef As String
        Public Property SumInsured As Decimal
        Public Property SettlementDate As Date
        Public Property ContainerCount As Integer
        Public Property ReserveAmount As Decimal
        Public Property Remarks As String
        Public Property CreatedBy As String
        Public Property PortOfDischarge As String
        Public Property StatusCode As String
        Public Property CreatedTs As DateTime
        Public Property CountryCode As String
        Public Property ApprovedFlag As Boolean
        Public Property PerilCode As String

    End Class

    ''' <summary>
    ''' Liability deductible posts after the broker amends the slip.
    ''' </summary>
    Public Class LiabilityDeductibleProcessor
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
        ''' Liability deductible posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateDeductibleNo(ByVal rec As LiabilityDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DeductibleNo) Then
                problems.Add("Deductible no is required")
            ElseIf rec.DeductibleNo.Length > 12 Then
                problems.Add("Deductible no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability deductible allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability deductible posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As LiabilityDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability deductible archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As LiabilityDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2007, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability deductible re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As LiabilityDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability deductible enriches for the nightly close.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As LiabilityDeductibleProcessorRow) As List(Of String)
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
        ''' Liability deductible approves for sanction screening.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As LiabilityDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability deductible re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As LiabilityDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability deductible reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As LiabilityDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability deductible loads for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As LiabilityDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability deductible approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As LiabilityDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability deductible loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As LiabilityDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability deductible validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As LiabilityDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability deductible archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As LiabilityDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability deductible screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As LiabilityDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2003, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability deductible loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As LiabilityDeductibleProcessorRow) As List(Of String)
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
        ''' Liability deductible reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As LiabilityDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability deductible loads when the vessel changes flag.
        ''' </summary>
        Public Function FindLiabilityDeductibleByKey(ByVal containerCount As Integer) As List(Of LiabilityDeductibleProcessorRow)
            Dim result As New List(Of LiabilityDeductibleProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, LIABILITY_REF, SUM_INSURED, SETTLEMENT_DATE, CONTAINER_COUNT FROM dbo.LIABILITY_DEDUCTIBLE WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityDeductibleProcessorRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability deductible archives ahead of the audit cut-off.
        ''' </summary>
        Public Function FindLiabilityDeductibleByKey2(ByVal countryCode As String) As List(Of LiabilityDeductibleProcessorRow)
            Dim result As New List(Of LiabilityDeductibleProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, LIABILITY_REF, SUM_INSURED, SETTLEMENT_DATE, CONTAINER_COUNT FROM dbo.LIABILITY_DEDUCTIBLE WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityDeductibleProcessorRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability deductible validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As LiabilityDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability deductible recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As LiabilityDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability deductible re-rates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability deductible validates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability deductible reverses for the monthly bordereau.
        ''' </summary>
        Public Function FindLiabilityDeductibleOpen(ByVal reserveAmount As Decimal) As List(Of LiabilityDeductibleProcessorRow)
            Dim result As New List(Of LiabilityDeductibleProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, LIABILITY_REF, SUM_INSURED, SETTLEMENT_DATE, CONTAINER_COUNT FROM dbo.LIABILITY_DEDUCTIBLE WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityDeductibleProcessorRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability deductible approves after the broker amends the slip.
        ''' </summary>
        Public Function FindLiabilityDeductibleOpen2(ByVal statusCode As String) As List(Of LiabilityDeductibleProcessorRow)
            Dim result As New List(Of LiabilityDeductibleProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, LIABILITY_REF, SUM_INSURED, SETTLEMENT_DATE, CONTAINER_COUNT FROM dbo.LIABILITY_DEDUCTIBLE WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityDeductibleProcessorRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.ContainerCount = rdr.GetInt32(4)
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
