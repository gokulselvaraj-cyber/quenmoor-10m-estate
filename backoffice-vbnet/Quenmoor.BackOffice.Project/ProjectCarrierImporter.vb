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

Namespace Quenmoor.BackOffice.Project

    ''' <summary>Project carrier record as stored by the back office.</summary>
    Public Class ProjectCarrierImporterRow
        Public Property CarrierNo As String
        Public Property ProjectRef As String
        Public Property DeductibleAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property VoyageRef As String
        Public Property CurrencyCode As String
        Public Property Priority As Integer
        Public Property InsuredName As String
        Public Property ReserveAmount As Decimal
        Public Property GrossWeightKg As Decimal

    End Class

    ''' <summary>
    ''' Project carrier re-rates for the nightly close.
    ''' </summary>
    Public Class ProjectCarrierImporter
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
        ''' Project carrier validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCarrierNo(ByVal rec As ProjectCarrierImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CarrierNo) Then
                problems.Add("Carrier no is required")
            ElseIf rec.CarrierNo.Length > 12 Then
                problems.Add("Carrier no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project carrier allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectCarrierImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project carrier reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ProjectCarrierImporterRow) As List(Of String)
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
        ''' Project carrier posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ProjectCarrierImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project carrier re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ProjectCarrierImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project carrier loads for the nightly close.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ProjectCarrierImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project carrier re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ProjectCarrierImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project carrier reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ProjectCarrierImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project carrier posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ProjectCarrierImporterRow) As List(Of String)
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
        ''' Project carrier reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As ProjectCarrierImporterRow) As List(Of String)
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
        ''' Project carrier posts for sanction screening.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As ProjectCarrierImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project carrier reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function FindProjectCarrierByBroker(ByVal grossWeightKg As Decimal) As List(Of ProjectCarrierImporterRow)
            Dim result As New List(Of ProjectCarrierImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, VOYAGE_REF FROM dbo.PROJECT_CARRIER WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCarrierImporterRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.VoyageRef = rdr.GetString(4)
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
