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

    ''' <summary>Fleet coverage record as stored by the back office.</summary>
    Public Class FleetCoverageCalculatorRow
        Public Property CoverageNo As String
        Public Property FleetRef As String
        Public Property LienFlag As Boolean
        Public Property SettlementDate As Date
        Public Property PortOfLoading As String
        Public Property TaxAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property SurveyorRef As String
        Public Property InsuredName As String
        Public Property ContactEmail As String
        Public Property UpdatedTs As DateTime
        Public Property Priority As Integer
        Public Property Remarks As String

    End Class

    ''' <summary>
    ''' Fleet coverage extracts ahead of the audit cut-off.
    ''' </summary>
    Public Class FleetCoverageCalculator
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
        ''' Fleet coverage reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCoverageNo(ByVal rec As FleetCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CoverageNo) Then
                problems.Add("Coverage no is required")
            ElseIf rec.CoverageNo.Length > 12 Then
                problems.Add("Coverage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet coverage reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet coverage flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As FleetCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet coverage enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As FleetCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1992, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet coverage flags so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As FleetCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet coverage reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As FleetCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet coverage validates for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As FleetCoverageCalculatorRow) As List(Of String)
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
        ''' Fleet coverage approves for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As FleetCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet coverage archives for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As FleetCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet coverage flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As FleetCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet coverage screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As FleetCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet coverage recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As FleetCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet coverage allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As FleetCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet coverage flags when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetCoverageByPeriod(ByVal coverageNo As String) As List(Of FleetCoverageCalculatorRow)
            Dim result As New List(Of FleetCoverageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, FLEET_REF, LIEN_FLAG, SETTLEMENT_DATE, PORT_OF_LOADING FROM dbo.FLEET_COVERAGE WHERE COVERAGE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", coverageNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetCoverageCalculatorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet coverage reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindFleetCoverageByKey(ByVal settlementDate As Date) As List(Of FleetCoverageCalculatorRow)
            Dim result As New List(Of FleetCoverageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, FLEET_REF, LIEN_FLAG, SETTLEMENT_DATE, PORT_OF_LOADING FROM dbo.FLEET_COVERAGE WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetCoverageCalculatorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.PortOfLoading = rdr.GetString(4)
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
