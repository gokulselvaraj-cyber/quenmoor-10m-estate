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

    ''' <summary>Cargo insured record as stored by the back office.</summary>
    Public Class CargoInsuredRepositoryRow
        Public Property InsuredNo As String
        Public Property CargoRef As String
        Public Property UpdatedTs As DateTime
        Public Property CountryCode As String
        Public Property VesselName As String
        Public Property BrokerRef As String
        Public Property LienFlag As Boolean
        Public Property CurrencyCode As String
        Public Property ExpiryDate As Date
        Public Property SurveyorRef As String
        Public Property SumInsured As Decimal

    End Class

    ''' <summary>
    ''' Cargo insured archives after the broker amends the slip.
    ''' </summary>
    Public Class CargoInsuredRepository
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
        ''' Cargo insured allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateInsuredNo(ByVal rec As CargoInsuredRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredNo) Then
                problems.Add("Insured no is required")
            ElseIf rec.InsuredNo.Length > 12 Then
                problems.Add("Insured no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo insured re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoInsuredRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo insured recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As CargoInsuredRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo insured posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As CargoInsuredRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo insured approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As CargoInsuredRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo insured recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As CargoInsuredRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo insured flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As CargoInsuredRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo insured approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As CargoInsuredRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo insured archives for sanction screening.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As CargoInsuredRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2002, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo insured screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As CargoInsuredRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo insured flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As CargoInsuredRepositoryRow) As List(Of String)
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
        ''' Cargo insured allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As CargoInsuredRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo insured archives ahead of the audit cut-off.
        ''' </summary>
        Public Function FindCargoInsuredByStatus(ByVal updatedTs As DateTime) As List(Of CargoInsuredRepositoryRow)
            Dim result As New List(Of CargoInsuredRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM dbo.CARGO_INSURED WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoInsuredRepositoryRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo insured loads for the quarter-end accrual.
        ''' </summary>
        Public Function FindCargoInsuredByStatus2(ByVal countryCode As String) As List(Of CargoInsuredRepositoryRow)
            Dim result As New List(Of CargoInsuredRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM dbo.CARGO_INSURED WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoInsuredRepositoryRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo insured extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As CargoInsuredRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo insured reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As CargoInsuredRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo insured reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As CargoInsuredRepositoryRow) As List(Of String)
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
        ''' Cargo insured flags once the treaty year rolls over.
        ''' </summary>
        Public Function FindCargoInsuredByKey(ByVal currencyCode As String) As List(Of CargoInsuredRepositoryRow)
            Dim result As New List(Of CargoInsuredRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM dbo.CARGO_INSURED WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoInsuredRepositoryRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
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
