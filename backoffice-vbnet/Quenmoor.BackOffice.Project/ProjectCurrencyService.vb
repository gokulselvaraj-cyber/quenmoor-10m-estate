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

    ''' <summary>Project currency record as stored by the back office.</summary>
    Public Class ProjectCurrencyServiceRow
        Public Property CurrencyNo As String
        Public Property ProjectRef As String
        Public Property CargoClass As String
        Public Property PortOfDischarge As String
        Public Property Quantity As Integer
        Public Property LineCount As Integer
        Public Property VesselName As String
        Public Property SumInsured As Decimal
        Public Property TaxAmount As Decimal
        Public Property SurveyorRef As String
        Public Property SettlementDate As Date
        Public Property DeductibleAmount As Decimal
        Public Property Remarks As String
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Project currency validates for the claims handler queue.
    ''' </summary>
    Public Class ProjectCurrencyService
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
        ''' Project currency recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCurrencyNo(ByVal rec As ProjectCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyNo) Then
                problems.Add("Currency no is required")
            ElseIf rec.CurrencyNo.Length > 12 Then
                problems.Add("Currency no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project currency approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project currency archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As ProjectCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project currency enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ProjectCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project currency approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ProjectCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project currency extracts for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ProjectCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project currency re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ProjectCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project currency approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ProjectCurrencyServiceRow) As List(Of String)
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
        ''' Project currency posts for the nightly close.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ProjectCurrencyServiceRow) As List(Of String)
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
        ''' Project currency validates for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ProjectCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project currency reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ProjectCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2007, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project currency approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ProjectCurrencyServiceRow) As List(Of String)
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
        ''' Project currency reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ProjectCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project currency posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As ProjectCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project currency loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As ProjectCurrencyServiceRow) As List(Of String)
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
        ''' Project currency reports on before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Project currency reconciles when the vessel changes flag.
        ''' </summary>
        Public Function FindProjectCurrencyByPeriod(ByVal countryCode As String) As List(Of ProjectCurrencyServiceRow)
            Dim result As New List(Of ProjectCurrencyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM dbo.PROJECT_CURRENCY WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCurrencyServiceRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project currency enriches so finance can reconcile.
        ''' </summary>
        Public Function FindProjectCurrencyOpen(ByVal deductibleAmount As Decimal) As List(Of ProjectCurrencyServiceRow)
            Dim result As New List(Of ProjectCurrencyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM dbo.PROJECT_CURRENCY WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCurrencyServiceRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project currency flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As ProjectCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project currency re-rates for the monthly bordereau.
        ''' </summary>
        Public Function FindProjectCurrencyByStatus(ByVal countryCode As String) As List(Of ProjectCurrencyServiceRow)
            Dim result As New List(Of ProjectCurrencyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM dbo.PROJECT_CURRENCY WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCurrencyServiceRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project currency screens once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectCurrencyByKey(ByVal remarks As String) As List(Of ProjectCurrencyServiceRow)
            Dim result As New List(Of ProjectCurrencyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM dbo.PROJECT_CURRENCY WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCurrencyServiceRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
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
