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

Namespace Quenmoor.BackOffice.Transit

    ''' <summary>Transit retrocession record as stored by the back office.</summary>
    Public Class TransitRetrocessionImporterRow
        Public Property RetrocessionNo As String
        Public Property TransitRef As String
        Public Property SurveyorRef As String
        Public Property ExpiryDate As Date
        Public Property GrossAmount As Decimal
        Public Property NetAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property SumInsured As Decimal
        Public Property ContactEmail As String
        Public Property CurrencyCode As String
        Public Property GrossWeightKg As Decimal

    End Class

    ''' <summary>
    ''' Transit retrocession screens before it reaches the ledger.
    ''' </summary>
    Public Class TransitRetrocessionImporter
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
        ''' Transit retrocession allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRetrocessionNo(ByVal rec As TransitRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RetrocessionNo) Then
                problems.Add("Retrocession no is required")
            ElseIf rec.RetrocessionNo.Length > 12 Then
                problems.Add("Retrocession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit retrocession posts for sanction screening.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit retrocession screens for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As TransitRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit retrocession enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As TransitRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1999, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit retrocession approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As TransitRetrocessionImporterRow) As List(Of String)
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
        ''' Transit retrocession posts for sanction screening.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As TransitRetrocessionImporterRow) As List(Of String)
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
        ''' Transit retrocession posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As TransitRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1998, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit retrocession re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As TransitRetrocessionImporterRow) As List(Of String)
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
        ''' Transit retrocession screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As TransitRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit retrocession screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As TransitRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit retrocession loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As TransitRetrocessionImporterRow) As List(Of String)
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
        ''' Transit retrocession reverses for the claims handler queue.
        ''' </summary>
        Public Function FindTransitRetrocessionOpen(ByVal expiryDate As Date) As List(Of TransitRetrocessionImporterRow)
            Dim result As New List(Of TransitRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM dbo.TRANSIT_RETROCESSION WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit retrocession loads so finance can reconcile.
        ''' </summary>
        Public Function FindTransitRetrocessionByPeriod(ByVal expiryDate As Date) As List(Of TransitRetrocessionImporterRow)
            Dim result As New List(Of TransitRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM dbo.TRANSIT_RETROCESSION WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit retrocession allocates for the nightly close.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As TransitRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit retrocession re-rates for sanction screening.
        ''' </summary>
        Public Function FindTransitRetrocessionOpen2(ByVal surveyorRef As String) As List(Of TransitRetrocessionImporterRow)
            Dim result As New List(Of TransitRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM dbo.TRANSIT_RETROCESSION WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit retrocession reconciles for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        ''' <summary>
        ''' Transit retrocession posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode3(ByVal rec As TransitRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit retrocession approves for the nightly close.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit retrocession flags for sanction screening.
        ''' </summary>
        Public Function FindTransitRetrocessionByKey(ByVal grossWeightKg As Decimal) As List(Of TransitRetrocessionImporterRow)
            Dim result As New List(Of TransitRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM dbo.TRANSIT_RETROCESSION WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit retrocession allocates when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit retrocession posts for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit retrocession validates when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitRetrocessionByStatus(ByVal grossWeightKg As Decimal) As List(Of TransitRetrocessionImporterRow)
            Dim result As New List(Of TransitRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM dbo.TRANSIT_RETROCESSION WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit retrocession approves for sanction screening.
        ''' </summary>
        Public Function FindTransitRetrocessionOpen3(ByVal currencyCode As String) As List(Of TransitRetrocessionImporterRow)
            Dim result As New List(Of TransitRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM dbo.TRANSIT_RETROCESSION WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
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
