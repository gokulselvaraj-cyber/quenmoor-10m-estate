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

    ''' <summary>Offshore manifest record as stored by the back office.</summary>
    Public Class OffshoreManifestCalculatorRow
        Public Property ManifestNo As String
        Public Property OffshoreRef As String
        Public Property SurveyorRef As String
        Public Property LienFlag As Boolean
        Public Property GrossAmount As Decimal
        Public Property StatusCode As String
        Public Property NetAmount As Decimal
        Public Property ExpiryDate As Date
        Public Property CountryCode As String
        Public Property VoyageRef As String
        Public Property PortOfDischarge As String
        Public Property GrossWeightKg As Decimal

    End Class

    ''' <summary>
    ''' Offshore manifest loads for the monthly bordereau.
    ''' </summary>
    Public Class OffshoreManifestCalculator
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
        ''' Offshore manifest re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateManifestNo(ByVal rec As OffshoreManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ManifestNo) Then
                problems.Add("Manifest no is required")
            ElseIf rec.ManifestNo.Length > 12 Then
                problems.Add("Manifest no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore manifest approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore manifest allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As OffshoreManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore manifest allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As OffshoreManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore manifest archives for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore manifest reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As OffshoreManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore manifest flags for the nightly close.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As OffshoreManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore manifest re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As OffshoreManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1993, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore manifest re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As OffshoreManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore manifest recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As OffshoreManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore manifest approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As OffshoreManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore manifest extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As OffshoreManifestCalculatorRow) As List(Of String)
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
        ''' Offshore manifest reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As OffshoreManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 5000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore manifest posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As OffshoreManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore manifest reconciles for the claims handler queue.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore manifest enriches for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreManifestByStatus(ByVal portOfDischarge As String) As List(Of OffshoreManifestCalculatorRow)
            Dim result As New List(Of OffshoreManifestCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, OFFSHORE_REF, SURVEYOR_REF, LIEN_FLAG, GROSS_AMOUNT FROM dbo.OFFSHORE_MANIFEST WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreManifestCalculatorRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore manifest flags after the broker amends the slip.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore manifest flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As OffshoreManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2001, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore manifest screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As OffshoreManifestCalculatorRow) As List(Of String)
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
        ''' Offshore manifest posts so finance can reconcile.
        ''' </summary>
        Public Function FindOffshoreManifestOpen(ByVal surveyorRef As String) As List(Of OffshoreManifestCalculatorRow)
            Dim result As New List(Of OffshoreManifestCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, OFFSHORE_REF, SURVEYOR_REF, LIEN_FLAG, GROSS_AMOUNT FROM dbo.OFFSHORE_MANIFEST WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreManifestCalculatorRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore manifest approves for the monthly bordereau.
        ''' </summary>
        Public Function FindOffshoreManifestByPeriod(ByVal offshoreRef As String) As List(Of OffshoreManifestCalculatorRow)
            Dim result As New List(Of OffshoreManifestCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, OFFSHORE_REF, SURVEYOR_REF, LIEN_FLAG, GROSS_AMOUNT FROM dbo.OFFSHORE_MANIFEST WHERE OFFSHORE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", offshoreRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreManifestCalculatorRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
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
