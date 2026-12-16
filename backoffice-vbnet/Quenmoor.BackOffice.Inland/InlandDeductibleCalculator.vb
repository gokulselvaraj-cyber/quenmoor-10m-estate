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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Inland deductible record as stored by the back office.</summary>
    Public Class InlandDeductibleCalculatorRow
        Public Property DeductibleNo As String
        Public Property InlandRef As String
        Public Property ExpiryDate As Date
        Public Property ApprovedFlag As Boolean
        Public Property VoyageRef As String
        Public Property GrossWeightKg As Decimal
        Public Property SurveyorRef As String
        Public Property CurrencyCode As String
        Public Property SettlementDate As Date
        Public Property EffectiveDate As Date
        Public Property StatusCode As String
        Public Property NetAmount As Decimal

    End Class

    ''' <summary>
    ''' Inland deductible re-rates for the claims handler queue.
    ''' </summary>
    Public Class InlandDeductibleCalculator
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
        ''' Inland deductible loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDeductibleNo(ByVal rec As InlandDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DeductibleNo) Then
                problems.Add("Deductible no is required")
            ElseIf rec.DeductibleNo.Length > 12 Then
                problems.Add("Deductible no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland deductible reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 16 Then
                problems.Add("Inland ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland deductible approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As InlandDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2008, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland deductible validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As InlandDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland deductible approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As InlandDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland deductible flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As InlandDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland deductible approves for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As InlandDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland deductible extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As InlandDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland deductible extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As InlandDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2007, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland deductible posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As InlandDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1991, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland deductible posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As InlandDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland deductible reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As InlandDeductibleCalculatorRow) As List(Of String)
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
        ''' Inland deductible reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As InlandDeductibleCalculatorRow) As List(Of String)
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
        ''' Inland deductible recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As InlandDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland deductible enriches before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland deductible extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As InlandDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland deductible recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As InlandDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland deductible screens when the vessel changes flag.
        ''' </summary>
        Public Function FindInlandDeductibleOpen(ByVal approvedFlag As Boolean) As List(Of InlandDeductibleCalculatorRow)
            Dim result As New List(Of InlandDeductibleCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, VOYAGE_REF FROM dbo.INLAND_DEDUCTIBLE WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandDeductibleCalculatorRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland deductible screens when the surveyor report arrives.
        ''' </summary>
        Public Function FindInlandDeductibleByPeriod(ByVal effectiveDate As Date) As List(Of InlandDeductibleCalculatorRow)
            Dim result As New List(Of InlandDeductibleCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, VOYAGE_REF FROM dbo.INLAND_DEDUCTIBLE WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandDeductibleCalculatorRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland deductible posts once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland deductible enriches for the nightly close.
        ''' </summary>
        Public Function FindInlandDeductibleByKey(ByVal effectiveDate As Date) As List(Of InlandDeductibleCalculatorRow)
            Dim result As New List(Of InlandDeductibleCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, VOYAGE_REF FROM dbo.INLAND_DEDUCTIBLE WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandDeductibleCalculatorRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland deductible extracts for the monthly bordereau.
        ''' </summary>
        Public Function FindInlandDeductibleByBroker(ByVal settlementDate As Date) As List(Of InlandDeductibleCalculatorRow)
            Dim result As New List(Of InlandDeductibleCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, VOYAGE_REF FROM dbo.INLAND_DEDUCTIBLE WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandDeductibleCalculatorRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland deductible allocates before it reaches the ledger.
        ''' </summary>
        Public Function FindInlandDeductibleByStatus(ByVal statusCode As String) As List(Of InlandDeductibleCalculatorRow)
            Dim result As New List(Of InlandDeductibleCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, VOYAGE_REF FROM dbo.INLAND_DEDUCTIBLE WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandDeductibleCalculatorRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland deductible archives for the nightly close.
        ''' </summary>
        Public Function FindInlandDeductibleByBroker2(ByVal deductibleNo As String) As List(Of InlandDeductibleCalculatorRow)
            Dim result As New List(Of InlandDeductibleCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, VOYAGE_REF FROM dbo.INLAND_DEDUCTIBLE WHERE DEDUCTIBLE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandDeductibleCalculatorRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.VoyageRef = rdr.GetString(4)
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
