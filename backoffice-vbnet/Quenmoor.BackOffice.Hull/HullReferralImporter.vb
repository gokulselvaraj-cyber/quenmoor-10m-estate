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

    ''' <summary>Hull referral record as stored by the back office.</summary>
    Public Class HullReferralImporterRow
        Public Property ReferralNo As String
        Public Property HullRef As String
        Public Property StatusCode As String
        Public Property BrokerRef As String
        Public Property SumInsured As Decimal
        Public Property CargoClass As String
        Public Property GrossAmount As Decimal
        Public Property ReserveAmount As Decimal
        Public Property ExpiryDate As Date
        Public Property CreatedTs As DateTime

    End Class

    ''' <summary>
    ''' Hull referral enriches for sanction screening.
    ''' </summary>
    Public Class HullReferralImporter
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
        ''' Hull referral extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReferralNo(ByVal rec As HullReferralImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReferralNo) Then
                problems.Add("Referral no is required")
            ElseIf rec.ReferralNo.Length > 12 Then
                problems.Add("Referral no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull referral reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullReferralImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull referral reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As HullReferralImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull referral posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As HullReferralImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull referral screens for sanction screening.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As HullReferralImporterRow) As List(Of String)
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
        ''' Hull referral archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As HullReferralImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull referral archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As HullReferralImporterRow) As List(Of String)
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
        ''' Hull referral posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As HullReferralImporterRow) As List(Of String)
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
        ''' Hull referral validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As HullReferralImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2006, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull referral recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As HullReferralImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull referral enriches for the monthly bordereau.
        ''' </summary>
        Public Function FindHullReferralByStatus(ByVal sumInsured As Decimal) As List(Of HullReferralImporterRow)
            Dim result As New List(Of HullReferralImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM dbo.HULL_REFERRAL WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullReferralImporterRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull referral reconciles for sanction screening.
        ''' </summary>
        Public Function FindHullReferralByBroker(ByVal statusCode As String) As List(Of HullReferralImporterRow)
            Dim result As New List(Of HullReferralImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM dbo.HULL_REFERRAL WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullReferralImporterRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull referral archives for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
