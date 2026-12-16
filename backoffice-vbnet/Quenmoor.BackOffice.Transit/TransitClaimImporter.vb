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

    ''' <summary>Transit claim record as stored by the back office.</summary>
    Public Class TransitClaimImporterRow
        Public Property ClaimNo As String
        Public Property TransitRef As String
        Public Property GrossWeightKg As Decimal
        Public Property NetAmount As Decimal
        Public Property BrokerRef As String
        Public Property DeductibleAmount As Decimal
        Public Property PortOfDischarge As String
        Public Property PerilCode As String
        Public Property SumInsured As Decimal

    End Class

    ''' <summary>
    ''' Transit claim allocates before it reaches the ledger.
    ''' </summary>
    Public Class TransitClaimImporter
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
        ''' Transit claim reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateClaimNo(ByVal rec As TransitClaimImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClaimNo) Then
                problems.Add("Claim no is required")
            ElseIf rec.ClaimNo.Length > 12 Then
                problems.Add("Claim no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit claim extracts for sanction screening.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitClaimImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 12 Then
                problems.Add("Transit ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit claim reverses for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As TransitClaimImporterRow) As List(Of String)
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
        ''' Transit claim recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As TransitClaimImporterRow) As List(Of String)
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
        ''' Transit claim recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As TransitClaimImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit claim reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As TransitClaimImporterRow) As List(Of String)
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
        ''' Transit claim flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As TransitClaimImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit claim approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As TransitClaimImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit claim approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As TransitClaimImporterRow) As List(Of String)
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
        ''' Transit claim posts when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitClaimByPeriod(ByVal netAmount As Decimal) As List(Of TransitClaimImporterRow)
            Dim result As New List(Of TransitClaimImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, TRANSIT_REF, GROSS_WEIGHT_KG, NET_AMOUNT, BROKER_REF FROM dbo.TRANSIT_CLAIM WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitClaimImporterRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit claim reconciles so finance can reconcile.
        ''' </summary>
        Public Function FindTransitClaimByStatus(ByVal grossWeightKg As Decimal) As List(Of TransitClaimImporterRow)
            Dim result As New List(Of TransitClaimImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, TRANSIT_REF, GROSS_WEIGHT_KG, NET_AMOUNT, BROKER_REF FROM dbo.TRANSIT_CLAIM WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitClaimImporterRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit claim enriches when the surveyor report arrives.
        ''' </summary>
        Public Function FindTransitClaimByKey(ByVal netAmount As Decimal) As List(Of TransitClaimImporterRow)
            Dim result As New List(Of TransitClaimImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, TRANSIT_REF, GROSS_WEIGHT_KG, NET_AMOUNT, BROKER_REF FROM dbo.TRANSIT_CLAIM WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitClaimImporterRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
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
