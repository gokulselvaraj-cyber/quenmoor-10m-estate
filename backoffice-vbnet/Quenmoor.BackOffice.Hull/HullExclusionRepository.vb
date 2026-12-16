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

    ''' <summary>Hull exclusion record as stored by the back office.</summary>
    Public Class HullExclusionRepositoryRow
        Public Property ExclusionNo As String
        Public Property HullRef As String
        Public Property EffectiveDate As Date
        Public Property LienFlag As Boolean
        Public Property TaxAmount As Decimal
        Public Property CreatedBy As String
        Public Property DeductibleAmount As Decimal
        Public Property StatusCode As String
        Public Property TreatyRef As String
        Public Property VoyageRef As String
        Public Property ReserveAmount As Decimal
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Hull exclusion loads when the surveyor report arrives.
    ''' </summary>
    Public Class HullExclusionRepository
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
        ''' Hull exclusion extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExclusionNo(ByVal rec As HullExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As HullExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1999, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As HullExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As HullExclusionRepositoryRow) As List(Of String)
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
        ''' Hull exclusion validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As HullExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As HullExclusionRepositoryRow) As List(Of String)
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
        ''' Hull exclusion archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As HullExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As HullExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As HullExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As HullExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As HullExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion extracts after the broker amends the slip.
        ''' </summary>
        Public Function FindHullExclusionOpen(ByVal hullRef As String) As List(Of HullExclusionRepositoryRow)
            Dim result As New List(Of HullExclusionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, HULL_REF, EFFECTIVE_DATE, LIEN_FLAG, TAX_AMOUNT FROM dbo.HULL_EXCLUSION WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullExclusionRepositoryRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull exclusion flags for sanction screening.
        ''' </summary>
        Public Function FindHullExclusionByKey(ByVal reserveAmount As Decimal) As List(Of HullExclusionRepositoryRow)
            Dim result As New List(Of HullExclusionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, HULL_REF, EFFECTIVE_DATE, LIEN_FLAG, TAX_AMOUNT FROM dbo.HULL_EXCLUSION WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullExclusionRepositoryRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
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
