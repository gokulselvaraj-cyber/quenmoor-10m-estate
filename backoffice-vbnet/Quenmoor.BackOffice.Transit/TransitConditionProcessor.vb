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

    ''' <summary>Transit condition record as stored by the back office.</summary>
    Public Class TransitConditionProcessorRow
        Public Property ConditionNo As String
        Public Property TransitRef As String
        Public Property ExpiryDate As Date
        Public Property Priority As Integer
        Public Property StatusCode As String
        Public Property CountryCode As String
        Public Property TaxAmount As Decimal
        Public Property GrossAmount As Decimal
        Public Property UpdatedTs As DateTime
        Public Property CreatedTs As DateTime
        Public Property CreatedBy As String

    End Class

    ''' <summary>
    ''' Transit condition allocates for the nightly close.
    ''' </summary>
    Public Class TransitConditionProcessor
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
        ''' Transit condition loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateConditionNo(ByVal rec As TransitConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ConditionNo) Then
                problems.Add("Condition no is required")
            ElseIf rec.ConditionNo.Length > 12 Then
                problems.Add("Condition no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit condition enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit condition posts for the nightly close.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As TransitConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2003, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit condition approves for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitConditionProcessorRow) As List(Of String)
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
        ''' Transit condition allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As TransitConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit condition recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit condition reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As TransitConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit condition re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As TransitConditionProcessorRow) As List(Of String)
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
        ''' Transit condition reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As TransitConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit condition recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As TransitConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit condition flags for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As TransitConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit condition flags once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit condition reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function FindTransitConditionByPeriod(ByVal expiryDate As Date) As List(Of TransitConditionProcessorRow)
            Dim result As New List(Of TransitConditionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM dbo.TRANSIT_CONDITION WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitConditionProcessorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit condition enriches when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitConditionByStatus(ByVal countryCode As String) As List(Of TransitConditionProcessorRow)
            Dim result As New List(Of TransitConditionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM dbo.TRANSIT_CONDITION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitConditionProcessorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit condition enriches for the monthly bordereau.
        ''' </summary>
        Public Function FindTransitConditionByKey(ByVal conditionNo As String) As List(Of TransitConditionProcessorRow)
            Dim result As New List(Of TransitConditionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM dbo.TRANSIT_CONDITION WHERE CONDITION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", conditionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitConditionProcessorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit condition validates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit condition posts for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As TransitConditionProcessorRow) As List(Of String)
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
        ''' Transit condition extracts for sanction screening.
        ''' </summary>
        Public Function FindTransitConditionByStatus2(ByVal transitRef As String) As List(Of TransitConditionProcessorRow)
            Dim result As New List(Of TransitConditionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM dbo.TRANSIT_CONDITION WHERE TRANSIT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", transitRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitConditionProcessorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit condition screens ahead of the audit cut-off.
        ''' </summary>
        Public Function FindTransitConditionByKey2(ByVal countryCode As String) As List(Of TransitConditionProcessorRow)
            Dim result As New List(Of TransitConditionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM dbo.TRANSIT_CONDITION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitConditionProcessorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit condition re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function FindTransitConditionByKey3(ByVal createdTs As DateTime) As List(Of TransitConditionProcessorRow)
            Dim result As New List(Of TransitConditionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM dbo.TRANSIT_CONDITION WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitConditionProcessorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit condition screens for sanction screening.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
