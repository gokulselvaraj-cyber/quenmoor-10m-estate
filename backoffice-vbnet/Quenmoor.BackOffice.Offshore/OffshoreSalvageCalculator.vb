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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Offshore salvage record as stored by the back office.</summary>
    Public Class OffshoreSalvageCalculatorRow
        Public Property SalvageNo As String
        Public Property OffshoreRef As String
        Public Property Quantity As Integer
        Public Property GrossWeightKg As Decimal
        Public Property PerilCode As String
        Public Property VoyageRef As String
        Public Property InsuredName As String
        Public Property CountryCode As String
        Public Property NetAmount As Decimal
        Public Property Remarks As String
        Public Property TaxAmount As Decimal
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Offshore salvage reconciles for the nightly close.
    ''' </summary>
    Public Class OffshoreSalvageCalculator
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
        ''' Offshore salvage recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSalvageNo(ByVal rec As OffshoreSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SalvageNo) Then
                problems.Add("Salvage no is required")
            ElseIf rec.SalvageNo.Length > 12 Then
                problems.Add("Salvage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore salvage reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore salvage validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As OffshoreSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore salvage screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As OffshoreSalvageCalculatorRow) As List(Of String)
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
        ''' Offshore salvage flags for the nightly close.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As OffshoreSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore salvage archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As OffshoreSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore salvage reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As OffshoreSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore salvage archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As OffshoreSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore salvage enriches for the nightly close.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As OffshoreSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 5000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore salvage reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As OffshoreSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore salvage allocates for the nightly close.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As OffshoreSalvageCalculatorRow) As List(Of String)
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
        ''' Offshore salvage reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As OffshoreSalvageCalculatorRow) As List(Of String)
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
        ''' Offshore salvage posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As OffshoreSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore salvage recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateOffshoreRef2(ByVal rec As OffshoreSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore salvage archives when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreSalvageByBroker(ByVal countryCode As String) As List(Of OffshoreSalvageCalculatorRow)
            Dim result As New List(Of OffshoreSalvageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM dbo.OFFSHORE_SALVAGE WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreSalvageCalculatorRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore salvage validates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindOffshoreSalvageOpen(ByVal netAmount As Decimal) As List(Of OffshoreSalvageCalculatorRow)
            Dim result As New List(Of OffshoreSalvageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM dbo.OFFSHORE_SALVAGE WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreSalvageCalculatorRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore salvage re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function FindOffshoreSalvageByKey(ByVal quantity As Integer) As List(Of OffshoreSalvageCalculatorRow)
            Dim result As New List(Of OffshoreSalvageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM dbo.OFFSHORE_SALVAGE WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreSalvageCalculatorRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore salvage approves for the monthly bordereau.
        ''' </summary>
        Public Function FindOffshoreSalvageByKey2(ByVal perilCode As String) As List(Of OffshoreSalvageCalculatorRow)
            Dim result As New List(Of OffshoreSalvageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM dbo.OFFSHORE_SALVAGE WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreSalvageCalculatorRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore salvage allocates for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreSalvageByPeriod(ByVal voyageRef As String) As List(Of OffshoreSalvageCalculatorRow)
            Dim result As New List(Of OffshoreSalvageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM dbo.OFFSHORE_SALVAGE WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreSalvageCalculatorRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore salvage reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As OffshoreSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
