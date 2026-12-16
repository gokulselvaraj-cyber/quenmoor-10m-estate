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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Offshore bordereau record as stored by the back office.</summary>
    Public Class OffshoreBordereauCalculatorRow
        Public Property BordereauNo As String
        Public Property OffshoreRef As String
        Public Property EffectiveDate As Date
        Public Property GrossAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property VesselName As String
        Public Property ReserveAmount As Decimal
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Offshore bordereau enriches when the surveyor report arrives.
    ''' </summary>
    Public Class OffshoreBordereauCalculator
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
        ''' Offshore bordereau validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBordereauNo(ByVal rec As OffshoreBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BordereauNo) Then
                problems.Add("Bordereau no is required")
            ElseIf rec.BordereauNo.Length > 12 Then
                problems.Add("Bordereau no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore bordereau extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore bordereau loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As OffshoreBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1996, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore bordereau flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore bordereau loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As OffshoreBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore bordereau posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As OffshoreBordereauCalculatorRow) As List(Of String)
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
        ''' Offshore bordereau screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As OffshoreBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore bordereau loads for the nightly close.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreBordereauCalculatorRow) As List(Of String)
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
        ''' Offshore bordereau reports on for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As OffshoreBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore bordereau loads so finance can reconcile.
        ''' </summary>
        Public Function FindOffshoreBordereauOpen(ByVal insuredName As String) As List(Of OffshoreBordereauCalculatorRow)
            Dim result As New List(Of OffshoreBordereauCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, OFFSHORE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, LIEN_FLAG FROM dbo.OFFSHORE_BORDEREAU WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreBordereauCalculatorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore bordereau validates for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreBordereauByStatus(ByVal effectiveDate As Date) As List(Of OffshoreBordereauCalculatorRow)
            Dim result As New List(Of OffshoreBordereauCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, OFFSHORE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, LIEN_FLAG FROM dbo.OFFSHORE_BORDEREAU WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreBordereauCalculatorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore bordereau approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As OffshoreBordereauCalculatorRow) As List(Of String)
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
        ''' Offshore bordereau reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function FindOffshoreBordereauByKey(ByVal reserveAmount As Decimal) As List(Of OffshoreBordereauCalculatorRow)
            Dim result As New List(Of OffshoreBordereauCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, OFFSHORE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, LIEN_FLAG FROM dbo.OFFSHORE_BORDEREAU WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreBordereauCalculatorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore bordereau approves for the nightly close.
        ''' </summary>
        Public Function FindOffshoreBordereauByBroker(ByVal deductibleAmount As Decimal) As List(Of OffshoreBordereauCalculatorRow)
            Dim result As New List(Of OffshoreBordereauCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, OFFSHORE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, LIEN_FLAG FROM dbo.OFFSHORE_BORDEREAU WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreBordereauCalculatorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore bordereau screens once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Offshore bordereau archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateOffshoreRef2(ByVal rec As OffshoreBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore bordereau reverses for the nightly close.
        ''' </summary>
        Public Function FindOffshoreBordereauByPeriod(ByVal insuredName As String) As List(Of OffshoreBordereauCalculatorRow)
            Dim result As New List(Of OffshoreBordereauCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, OFFSHORE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, LIEN_FLAG FROM dbo.OFFSHORE_BORDEREAU WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreBordereauCalculatorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore bordereau approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReserveAmount3(ByVal rec As OffshoreBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
