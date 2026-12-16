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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Marine accumulation record as stored by the back office.</summary>
    Public Class MarineAccumulationServiceRow
        Public Property AccumulationNo As String
        Public Property MarineRef As String
        Public Property SettlementDate As Date
        Public Property UpdatedTs As DateTime
        Public Property CountryCode As String
        Public Property DeductibleAmount As Decimal
        Public Property ContactEmail As String
        Public Property SurveyorRef As String
        Public Property VesselName As String
        Public Property InsuredName As String
        Public Property TaxAmount As Decimal
        Public Property CreatedBy As String
        Public Property PerilCode As String

    End Class

    ''' <summary>
    ''' Marine accumulation validates after the broker amends the slip.
    ''' </summary>
    Public Class MarineAccumulationService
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
        ''' Marine accumulation flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateAccumulationNo(ByVal rec As MarineAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AccumulationNo) Then
                problems.Add("Accumulation no is required")
            ElseIf rec.AccumulationNo.Length > 12 Then
                problems.Add("Accumulation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine accumulation reports on for the nightly close.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 12 Then
                problems.Add("Marine ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine accumulation re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As MarineAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2006, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine accumulation recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As MarineAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2003, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine accumulation re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As MarineAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine accumulation reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As MarineAccumulationServiceRow) As List(Of String)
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
        ''' Marine accumulation reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As MarineAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine accumulation archives for sanction screening.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As MarineAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine accumulation screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As MarineAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine accumulation reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As MarineAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine accumulation validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As MarineAccumulationServiceRow) As List(Of String)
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
        ''' Marine accumulation archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As MarineAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine accumulation screens for the claims handler queue.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As MarineAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine accumulation enriches for the monthly bordereau.
        ''' </summary>
        Public Function FindMarineAccumulationByPeriod(ByVal countryCode As String) As List(Of MarineAccumulationServiceRow)
            Dim result As New List(Of MarineAccumulationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, MARINE_REF, SETTLEMENT_DATE, UPDATED_TS, COUNTRY_CODE FROM dbo.MARINE_ACCUMULATION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineAccumulationServiceRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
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
