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

    ''' <summary>Offshore voyage record as stored by the back office.</summary>
    Public Class OffshoreVoyageServiceRow
        Public Property VoyageNo As String
        Public Property OffshoreRef As String
        Public Property CountryCode As String
        Public Property GrossAmount As Decimal
        Public Property Remarks As String
        Public Property NetAmount As Decimal
        Public Property RatePct As Decimal
        Public Property Quantity As Integer
        Public Property TaxAmount As Decimal
        Public Property VoyageRef As String

    End Class

    ''' <summary>
    ''' Offshore voyage screens for the monthly bordereau.
    ''' </summary>
    Public Class OffshoreVoyageService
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
        ''' Offshore voyage reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateVoyageNo(ByVal rec As OffshoreVoyageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageNo) Then
                problems.Add("Voyage no is required")
            ElseIf rec.VoyageNo.Length > 12 Then
                problems.Add("Voyage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore voyage re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreVoyageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore voyage reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As OffshoreVoyageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore voyage screens for the nightly close.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreVoyageServiceRow) As List(Of String)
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
        ''' Offshore voyage validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As OffshoreVoyageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore voyage enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As OffshoreVoyageServiceRow) As List(Of String)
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
        ''' Offshore voyage extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As OffshoreVoyageServiceRow) As List(Of String)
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
        ''' Offshore voyage approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As OffshoreVoyageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore voyage validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As OffshoreVoyageServiceRow) As List(Of String)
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
        ''' Offshore voyage reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As OffshoreVoyageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore voyage validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As OffshoreVoyageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore voyage allocates when the vessel changes flag.
        ''' </summary>
        Public Function FindOffshoreVoyageOpen(ByVal taxAmount As Decimal) As List(Of OffshoreVoyageServiceRow)
            Dim result As New List(Of OffshoreVoyageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM dbo.OFFSHORE_VOYAGE WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreVoyageServiceRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore voyage extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRemarks3(ByVal rec As OffshoreVoyageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
