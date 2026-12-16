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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo accumulation record as stored by the back office.</summary>
    Public Class CargoAccumulationRepositoryRow
        Public Property AccumulationNo As String
        Public Property CargoRef As String
        Public Property SumInsured As Decimal
        Public Property DeductibleAmount As Decimal
        Public Property PortOfLoading As String
        Public Property GrossWeightKg As Decimal
        Public Property CurrencyCode As String
        Public Property Quantity As Integer
        Public Property LineCount As Integer
        Public Property ContactEmail As String
        Public Property EffectiveDate As Date
        Public Property SettlementDate As Date
        Public Property PerilCode As String
        Public Property SurveyorRef As String

    End Class

    ''' <summary>
    ''' Cargo accumulation allocates for the nightly close.
    ''' </summary>
    Public Class CargoAccumulationRepository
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
        ''' Cargo accumulation reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateAccumulationNo(ByVal rec As CargoAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AccumulationNo) Then
                problems.Add("Accumulation no is required")
            ElseIf rec.AccumulationNo.Length > 12 Then
                problems.Add("Accumulation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo accumulation reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo accumulation allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As CargoAccumulationRepositoryRow) As List(Of String)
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
        ''' Cargo accumulation allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As CargoAccumulationRepositoryRow) As List(Of String)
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
        ''' Cargo accumulation approves for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As CargoAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo accumulation reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As CargoAccumulationRepositoryRow) As List(Of String)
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
        ''' Cargo accumulation validates for the nightly close.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As CargoAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo accumulation enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As CargoAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo accumulation reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As CargoAccumulationRepositoryRow) As List(Of String)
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
        ''' Cargo accumulation archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As CargoAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo accumulation allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As CargoAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2003, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo accumulation posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As CargoAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2004, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo accumulation allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As CargoAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo accumulation enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As CargoAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo accumulation re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateAccumulationNo2(ByVal rec As CargoAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AccumulationNo) Then
                problems.Add("Accumulation no is required")
            ElseIf rec.AccumulationNo.Length > 12 Then
                problems.Add("Accumulation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo accumulation re-rates before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoAccumulationByBroker(ByVal cargoRef As String) As List(Of CargoAccumulationRepositoryRow)
            Dim result As New List(Of CargoAccumulationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM dbo.CARGO_ACCUMULATION WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoAccumulationRepositoryRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo accumulation archives for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo accumulation screens for sanction screening.
        ''' </summary>
        Public Function FindCargoAccumulationByBroker2(ByVal quantity As Integer) As List(Of CargoAccumulationRepositoryRow)
            Dim result As New List(Of CargoAccumulationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM dbo.CARGO_ACCUMULATION WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoAccumulationRepositoryRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo accumulation flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As CargoAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo accumulation flags for sanction screening.
        ''' </summary>
        Public Function FindCargoAccumulationByPeriod(ByVal cargoRef As String) As List(Of CargoAccumulationRepositoryRow)
            Dim result As New List(Of CargoAccumulationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM dbo.CARGO_ACCUMULATION WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoAccumulationRepositoryRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo accumulation posts when the vessel changes flag.
        ''' </summary>
        Public Function FindCargoAccumulationByKey(ByVal sumInsured As Decimal) As List(Of CargoAccumulationRepositoryRow)
            Dim result As New List(Of CargoAccumulationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM dbo.CARGO_ACCUMULATION WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoAccumulationRepositoryRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo accumulation reverses for the nightly close.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo accumulation reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As CargoAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo accumulation approves for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
