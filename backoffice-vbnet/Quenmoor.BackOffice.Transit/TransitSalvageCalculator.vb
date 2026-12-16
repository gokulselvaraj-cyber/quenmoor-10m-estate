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

    ''' <summary>Transit salvage record as stored by the back office.</summary>
    Public Class TransitSalvageCalculatorRow
        Public Property SalvageNo As String
        Public Property TransitRef As String
        Public Property CreatedTs As DateTime
        Public Property RatePct As Decimal
        Public Property DeductibleAmount As Decimal
        Public Property TreatyRef As String
        Public Property EffectiveDate As Date
        Public Property GrossWeightKg As Decimal
        Public Property ExpiryDate As Date
        Public Property ContainerCount As Integer
        Public Property VoyageRef As String

    End Class

    ''' <summary>
    ''' Transit salvage loads for the nightly close.
    ''' </summary>
    Public Class TransitSalvageCalculator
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
        ''' Transit salvage extracts for the nightly close.
        ''' </summary>
        Private Function ValidateSalvageNo(ByVal rec As TransitSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SalvageNo) Then
                problems.Add("Salvage no is required")
            ElseIf rec.SalvageNo.Length > 12 Then
                problems.Add("Salvage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit salvage posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 12 Then
                problems.Add("Transit ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit salvage re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As TransitSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit salvage enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As TransitSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit salvage archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As TransitSalvageCalculatorRow) As List(Of String)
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
        ''' Transit salvage allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As TransitSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit salvage enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As TransitSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1994, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit salvage approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As TransitSalvageCalculatorRow) As List(Of String)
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
        ''' Transit salvage flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As TransitSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1992, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit salvage reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As TransitSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit salvage reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As TransitSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit salvage allocates for the nightly close.
        ''' </summary>
        Public Function FindTransitSalvageByKey(ByVal voyageRef As String) As List(Of TransitSalvageCalculatorRow)
            Dim result As New List(Of TransitSalvageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM dbo.TRANSIT_SALVAGE WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitSalvageCalculatorRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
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
