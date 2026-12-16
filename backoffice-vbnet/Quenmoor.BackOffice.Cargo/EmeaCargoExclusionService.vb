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

    ''' <summary>Emea cargo exclusion record as stored by the back office.</summary>
    Public Class EmeaCargoExclusionServiceRow
        Public Property ExclusionNo As String
        Public Property CargoRef As String
        Public Property InsuredName As String
        Public Property GrossAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property PortOfDischarge As String
        Public Property CreatedTs As DateTime
        Public Property StatusCode As String
        Public Property EffectiveDate As Date
        Public Property TaxAmount As Decimal
        Public Property SurveyorRef As String

    End Class

    ''' <summary>
    ''' Emea cargo exclusion loads before it reaches the ledger.
    ''' </summary>
    Public Class EmeaCargoExclusionService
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
        ''' Emea cargo exclusion flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateExclusionNo(ByVal rec As EmeaCargoExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo exclusion recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As EmeaCargoExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo exclusion screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaCargoExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo exclusion extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaCargoExclusionServiceRow) As List(Of String)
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
        ''' Emea cargo exclusion enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaCargoExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo exclusion enriches for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaCargoExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo exclusion reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaCargoExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1997, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo exclusion recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaCargoExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo exclusion reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaCargoExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2008, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo exclusion archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaCargoExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo exclusion validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaCargoExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo exclusion reverses for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaCargoExclusionByKey(ByVal effectiveDate As Date) As List(Of EmeaCargoExclusionServiceRow)
            Dim result As New List(Of EmeaCargoExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, CARGO_REF, INSURED_NAME, GROSS_AMOUNT, LIEN_FLAG FROM dbo.EMEA_CARGO_EXCLUSION WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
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
        ''' Emea cargo exclusion archives for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea cargo exclusion extracts for the nightly close.
        ''' </summary>
        Public Function FindEmeaCargoExclusionByStatus(ByVal exclusionNo As String) As List(Of EmeaCargoExclusionServiceRow)
            Dim result As New List(Of EmeaCargoExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, CARGO_REF, INSURED_NAME, GROSS_AMOUNT, LIEN_FLAG FROM dbo.EMEA_CARGO_EXCLUSION WHERE EXCLUSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", exclusionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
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
        ''' Emea cargo exclusion reports on for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaCargoExclusionByKey2(ByVal surveyorRef As String) As List(Of EmeaCargoExclusionServiceRow)
            Dim result As New List(Of EmeaCargoExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, CARGO_REF, INSURED_NAME, GROSS_AMOUNT, LIEN_FLAG FROM dbo.EMEA_CARGO_EXCLUSION WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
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
        ''' Emea cargo exclusion allocates for the nightly close.
        ''' </summary>
        Public Function FindEmeaCargoExclusionOpen(ByVal surveyorRef As String) As List(Of EmeaCargoExclusionServiceRow)
            Dim result As New List(Of EmeaCargoExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, CARGO_REF, INSURED_NAME, GROSS_AMOUNT, LIEN_FLAG FROM dbo.EMEA_CARGO_EXCLUSION WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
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
        ''' Emea cargo exclusion re-rates for sanction screening.
        ''' </summary>
        Public Function FindEmeaCargoExclusionByPeriod(ByVal insuredName As String) As List(Of EmeaCargoExclusionServiceRow)
            Dim result As New List(Of EmeaCargoExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, CARGO_REF, INSURED_NAME, GROSS_AMOUNT, LIEN_FLAG FROM dbo.EMEA_CARGO_EXCLUSION WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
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
        ''' Emea cargo exclusion recalculates for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaCargoExclusionByBroker(ByVal effectiveDate As Date) As List(Of EmeaCargoExclusionServiceRow)
            Dim result As New List(Of EmeaCargoExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, CARGO_REF, INSURED_NAME, GROSS_AMOUNT, LIEN_FLAG FROM dbo.EMEA_CARGO_EXCLUSION WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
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
