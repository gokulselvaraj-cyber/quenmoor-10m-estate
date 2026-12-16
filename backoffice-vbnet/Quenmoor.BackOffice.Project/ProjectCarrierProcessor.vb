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

    ''' <summary>Project carrier record as stored by the back office.</summary>
    Public Class ProjectCarrierProcessorRow
        Public Property CarrierNo As String
        Public Property ProjectRef As String
        Public Property DeductibleAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property VoyageRef As String
        Public Property CurrencyCode As String
        Public Property Priority As Integer
        Public Property InsuredName As String
        Public Property ReserveAmount As Decimal
        Public Property GrossWeightKg As Decimal

    End Class

    ''' <summary>
    ''' Project carrier allocates when the vessel changes flag.
    ''' </summary>
    Public Class ProjectCarrierProcessor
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
        ''' Project carrier extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCarrierNo(ByVal rec As ProjectCarrierProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CarrierNo) Then
                problems.Add("Carrier no is required")
            ElseIf rec.CarrierNo.Length > 12 Then
                problems.Add("Carrier no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project carrier archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectCarrierProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project carrier flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ProjectCarrierProcessorRow) As List(Of String)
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
        ''' Project carrier reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ProjectCarrierProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project carrier enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ProjectCarrierProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project carrier loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ProjectCarrierProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project carrier validates for the nightly close.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ProjectCarrierProcessorRow) As List(Of String)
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
        ''' Project carrier loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ProjectCarrierProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project carrier posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ProjectCarrierProcessorRow) As List(Of String)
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
        ''' Project carrier recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As ProjectCarrierProcessorRow) As List(Of String)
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
        ''' Project carrier approves for the nightly close.
        ''' </summary>
        Public Function FindProjectCarrierOpen(ByVal currencyCode As String) As List(Of ProjectCarrierProcessorRow)
            Dim result As New List(Of ProjectCarrierProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, VOYAGE_REF FROM dbo.PROJECT_CARRIER WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCarrierProcessorRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project carrier reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As ProjectCarrierProcessorRow) As List(Of String)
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
        ''' Project carrier reverses once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectCarrierByKey(ByVal voyageRef As String) As List(Of ProjectCarrierProcessorRow)
            Dim result As New List(Of ProjectCarrierProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, VOYAGE_REF FROM dbo.PROJECT_CARRIER WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCarrierProcessorRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project carrier archives ahead of the audit cut-off.
        ''' </summary>
        Public Function FindProjectCarrierByKey2(ByVal grossWeightKg As Decimal) As List(Of ProjectCarrierProcessorRow)
            Dim result As New List(Of ProjectCarrierProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, VOYAGE_REF FROM dbo.PROJECT_CARRIER WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCarrierProcessorRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project carrier enriches so finance can reconcile.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project carrier loads after the broker amends the slip.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project carrier loads so finance can reconcile.
        ''' </summary>
        Public Function FindProjectCarrierByBroker(ByVal carrierNo As String) As List(Of ProjectCarrierProcessorRow)
            Dim result As New List(Of ProjectCarrierProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, VOYAGE_REF FROM dbo.PROJECT_CARRIER WHERE CARRIER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", carrierNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCarrierProcessorRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.LienFlag = rdr.GetBoolean(3)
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
