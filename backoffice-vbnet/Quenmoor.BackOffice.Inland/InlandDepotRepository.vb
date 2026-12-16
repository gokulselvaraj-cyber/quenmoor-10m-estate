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

    ''' <summary>Inland depot record as stored by the back office.</summary>
    Public Class InlandDepotRepositoryRow
        Public Property DepotNo As String
        Public Property InlandRef As String
        Public Property GrossWeightKg As Decimal
        Public Property GrossAmount As Decimal
        Public Property CountryCode As String
        Public Property TaxAmount As Decimal
        Public Property SurveyorRef As String
        Public Property CreatedBy As String
        Public Property Quantity As Integer
        Public Property ContainerCount As Integer
        Public Property InsuredName As String
        Public Property UpdatedTs As DateTime
        Public Property LienFlag As Boolean
        Public Property SumInsured As Decimal

    End Class

    ''' <summary>
    ''' Inland depot loads for sanction screening.
    ''' </summary>
    Public Class InlandDepotRepository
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
        ''' Inland depot posts for sanction screening.
        ''' </summary>
        Private Function ValidateDepotNo(ByVal rec As InlandDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DepotNo) Then
                problems.Add("Depot no is required")
            ElseIf rec.DepotNo.Length > 12 Then
                problems.Add("Depot no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland depot archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 16 Then
                problems.Add("Inland ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland depot enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As InlandDepotRepositoryRow) As List(Of String)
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
        ''' Inland depot recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As InlandDepotRepositoryRow) As List(Of String)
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
        ''' Inland depot reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As InlandDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland depot enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As InlandDepotRepositoryRow) As List(Of String)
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
        ''' Inland depot screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As InlandDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland depot re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As InlandDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland depot reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As InlandDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland depot reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As InlandDepotRepositoryRow) As List(Of String)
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
        ''' Inland depot archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As InlandDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland depot allocates for the nightly close.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As InlandDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland depot recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As InlandDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland depot flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As InlandDepotRepositoryRow) As List(Of String)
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
        ''' Inland depot archives after the broker amends the slip.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland depot recalculates before it reaches the ledger.
        ''' </summary>
        Public Function FindInlandDepotByKey(ByVal taxAmount As Decimal) As List(Of InlandDepotRepositoryRow)
            Dim result As New List(Of InlandDepotRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, INLAND_REF, GROSS_WEIGHT_KG, GROSS_AMOUNT, COUNTRY_CODE FROM dbo.INLAND_DEPOT WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandDepotRepositoryRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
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
        ''' Inland depot extracts for the nightly close.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Inland depot extracts once the treaty year rolls over.
        ''' </summary>
        Public Function FindInlandDepotByStatus(ByVal quantity As Integer) As List(Of InlandDepotRepositoryRow)
            Dim result As New List(Of InlandDepotRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, INLAND_REF, GROSS_WEIGHT_KG, GROSS_AMOUNT, COUNTRY_CODE FROM dbo.INLAND_DEPOT WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandDepotRepositoryRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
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
        ''' Inland depot re-rates for the claims handler queue.
        ''' </summary>
        Public Function FindInlandDepotByBroker(ByVal surveyorRef As String) As List(Of InlandDepotRepositoryRow)
            Dim result As New List(Of InlandDepotRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, INLAND_REF, GROSS_WEIGHT_KG, GROSS_AMOUNT, COUNTRY_CODE FROM dbo.INLAND_DEPOT WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandDepotRepositoryRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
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
