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

Namespace Quenmoor.BackOffice.Project

    ''' <summary>Project settlement record as stored by the back office.</summary>
    Public Class ProjectSettlementServiceRow
        Public Property SettlementNo As String
        Public Property ProjectRef As String
        Public Property SurveyorRef As String
        Public Property SumInsured As Decimal
        Public Property CreatedTs As DateTime
        Public Property DeductibleAmount As Decimal
        Public Property VoyageRef As String
        Public Property CurrencyCode As String
        Public Property GrossWeightKg As Decimal
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Project settlement loads for the quarter-end accrual.
    ''' </summary>
    Public Class ProjectSettlementService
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
        ''' Project settlement enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSettlementNo(ByVal rec As ProjectSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SettlementNo) Then
                problems.Add("Settlement no is required")
            ElseIf rec.SettlementNo.Length > 12 Then
                problems.Add("Settlement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project settlement allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project settlement reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ProjectSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project settlement reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ProjectSettlementServiceRow) As List(Of String)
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
        ''' Project settlement flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ProjectSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project settlement reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ProjectSettlementServiceRow) As List(Of String)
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
        ''' Project settlement posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ProjectSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project settlement reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ProjectSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project settlement allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As ProjectSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project settlement reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ProjectSettlementServiceRow) As List(Of String)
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
        ''' Project settlement loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As ProjectSettlementServiceRow) As List(Of String)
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
        ''' Project settlement reconciles before it reaches the ledger.
        ''' </summary>
        Public Function FindProjectSettlementByKey(ByVal settlementNo As String) As List(Of ProjectSettlementServiceRow)
            Dim result As New List(Of ProjectSettlementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM dbo.PROJECT_SETTLEMENT WHERE SETTLEMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectSettlementServiceRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project settlement loads for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As ProjectSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project settlement allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDeductibleAmount3(ByVal rec As ProjectSettlementServiceRow) As List(Of String)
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
        ''' Project settlement recalculates for the nightly close.
        ''' </summary>
        Public Function FindProjectSettlementByKey2(ByVal deductibleAmount As Decimal) As List(Of ProjectSettlementServiceRow)
            Dim result As New List(Of ProjectSettlementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM dbo.PROJECT_SETTLEMENT WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectSettlementServiceRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project settlement re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function FindProjectSettlementByPeriod(ByVal currencyCode As String) As List(Of ProjectSettlementServiceRow)
            Dim result As New List(Of ProjectSettlementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM dbo.PROJECT_SETTLEMENT WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectSettlementServiceRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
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
