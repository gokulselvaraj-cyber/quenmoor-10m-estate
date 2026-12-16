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

Namespace Quenmoor.BackOffice.Broker

    ''' <summary>Emea broker salvage record as stored by the back office.</summary>
    Public Class EmeaBrokerSalvageServiceRow
        Public Property SalvageNo As String
        Public Property BrokerRef As String
        Public Property VoyageRef As String
        Public Property GrossAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property LineCount As Integer
        Public Property CurrencyCode As String
        Public Property Remarks As String
        Public Property PortOfLoading As String
        Public Property CargoClass As String
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea broker salvage archives when the surveyor report arrives.
    ''' </summary>
    Public Class EmeaBrokerSalvageService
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
        ''' Emea broker salvage reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSalvageNo(ByVal rec As EmeaBrokerSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SalvageNo) Then
                problems.Add("Salvage no is required")
            ElseIf rec.SalvageNo.Length > 12 Then
                problems.Add("Salvage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker salvage loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaBrokerSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker salvage re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaBrokerSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker salvage re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaBrokerSalvageServiceRow) As List(Of String)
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
        ''' Emea broker salvage recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaBrokerSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker salvage flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaBrokerSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker salvage validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaBrokerSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker salvage reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaBrokerSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker salvage loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaBrokerSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker salvage reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaBrokerSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker salvage recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaBrokerSalvageServiceRow) As List(Of String)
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
        ''' Emea broker salvage allocates so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaBrokerSalvageByKey(ByVal grossAmount As Decimal) As List(Of EmeaBrokerSalvageServiceRow)
            Dim result As New List(Of EmeaBrokerSalvageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, BROKER_REF, VOYAGE_REF, GROSS_AMOUNT, CANCELLED_FLAG FROM dbo.EMEA_BROKER_SALVAGE WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerSalvageServiceRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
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
