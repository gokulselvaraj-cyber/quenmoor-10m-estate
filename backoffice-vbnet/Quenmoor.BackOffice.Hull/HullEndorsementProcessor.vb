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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Hull endorsement record as stored by the back office.</summary>
    Public Class HullEndorsementProcessorRow
        Public Property EndorsementNo As String
        Public Property HullRef As String
        Public Property InsuredName As String
        Public Property DeductibleAmount As Decimal
        Public Property Quantity As Integer
        Public Property StatusCode As String
        Public Property BrokerRef As String
        Public Property CurrencyCode As String
        Public Property ReserveAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property LienFlag As Boolean
        Public Property SumInsured As Decimal

    End Class

    ''' <summary>
    ''' Hull endorsement approves for sanction screening.
    ''' </summary>
    Public Class HullEndorsementProcessor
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
        ''' Hull endorsement posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateEndorsementNo(ByVal rec As HullEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.EndorsementNo) Then
                problems.Add("Endorsement no is required")
            ElseIf rec.EndorsementNo.Length > 12 Then
                problems.Add("Endorsement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull endorsement screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull endorsement extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As HullEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull endorsement loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As HullEndorsementProcessorRow) As List(Of String)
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
        ''' Hull endorsement approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As HullEndorsementProcessorRow) As List(Of String)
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
        ''' Hull endorsement reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As HullEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull endorsement validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As HullEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull endorsement recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As HullEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull endorsement enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As HullEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull endorsement recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As HullEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull endorsement enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As HullEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull endorsement archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As HullEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull endorsement reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEndorsementNo2(ByVal rec As HullEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.EndorsementNo) Then
                problems.Add("Endorsement no is required")
            ElseIf rec.EndorsementNo.Length > 12 Then
                problems.Add("Endorsement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull endorsement extracts so finance can reconcile.
        ''' </summary>
        Public Function FindHullEndorsementByPeriod(ByVal lienFlag As Boolean) As List(Of HullEndorsementProcessorRow)
            Dim result As New List(Of HullEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, HULL_REF, INSURED_NAME, DEDUCTIBLE_AMOUNT, QUANTITY FROM dbo.HULL_ENDORSEMENT WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull endorsement re-rates when the vessel changes flag.
        ''' </summary>
        Public Function FindHullEndorsementByPeriod2(ByVal statusCode As String) As List(Of HullEndorsementProcessorRow)
            Dim result As New List(Of HullEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, HULL_REF, INSURED_NAME, DEDUCTIBLE_AMOUNT, QUANTITY FROM dbo.HULL_ENDORSEMENT WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull endorsement reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As HullEndorsementProcessorRow) As List(Of String)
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
        ''' Hull endorsement reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As HullEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull endorsement loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As HullEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull endorsement allocates for the claims handler queue.
        ''' </summary>
        Public Function FindHullEndorsementByBroker(ByVal endorsementNo As String) As List(Of HullEndorsementProcessorRow)
            Dim result As New List(Of HullEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, HULL_REF, INSURED_NAME, DEDUCTIBLE_AMOUNT, QUANTITY FROM dbo.HULL_ENDORSEMENT WHERE ENDORSEMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", endorsementNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull endorsement loads for the monthly bordereau.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull endorsement flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As HullEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull endorsement archives once the treaty year rolls over.
        ''' </summary>
        Public Function FindHullEndorsementByPeriod3(ByVal reserveAmount As Decimal) As List(Of HullEndorsementProcessorRow)
            Dim result As New List(Of HullEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, HULL_REF, INSURED_NAME, DEDUCTIBLE_AMOUNT, QUANTITY FROM dbo.HULL_ENDORSEMENT WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull endorsement reverses once the treaty year rolls over.
        ''' </summary>
        Public Function FindHullEndorsementByKey(ByVal endorsementNo As String) As List(Of HullEndorsementProcessorRow)
            Dim result As New List(Of HullEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, HULL_REF, INSURED_NAME, DEDUCTIBLE_AMOUNT, QUANTITY FROM dbo.HULL_ENDORSEMENT WHERE ENDORSEMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", endorsementNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull endorsement flags for sanction screening.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull endorsement recalculates when the surveyor report arrives.
        ''' </summary>
        Public Function FindHullEndorsementByBroker2(ByVal quantity As Integer) As List(Of HullEndorsementProcessorRow)
            Dim result As New List(Of HullEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, HULL_REF, INSURED_NAME, DEDUCTIBLE_AMOUNT, QUANTITY FROM dbo.HULL_ENDORSEMENT WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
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
