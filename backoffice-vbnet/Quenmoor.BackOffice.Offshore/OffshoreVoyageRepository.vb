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
    Public Class OffshoreVoyageRepositoryRow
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
    ''' Offshore voyage reverses after the broker amends the slip.
    ''' </summary>
    Public Class OffshoreVoyageRepository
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
        ''' Offshore voyage enriches for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageNo(ByVal rec As OffshoreVoyageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageNo) Then
                problems.Add("Voyage no is required")
            ElseIf rec.VoyageNo.Length > 12 Then
                problems.Add("Voyage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore voyage enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreVoyageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore voyage extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As OffshoreVoyageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore voyage allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreVoyageRepositoryRow) As List(Of String)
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
        ''' Offshore voyage extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As OffshoreVoyageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore voyage archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As OffshoreVoyageRepositoryRow) As List(Of String)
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
        ''' Offshore voyage approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As OffshoreVoyageRepositoryRow) As List(Of String)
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
        ''' Offshore voyage posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As OffshoreVoyageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore voyage reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As OffshoreVoyageRepositoryRow) As List(Of String)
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
        ''' Offshore voyage screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As OffshoreVoyageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore voyage reports on for the claims handler queue.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore voyage allocates for the quarter-end accrual.
        ''' </summary>
        Public Function FindOffshoreVoyageByBroker(ByVal voyageNo As String) As List(Of OffshoreVoyageRepositoryRow)
            Dim result As New List(Of OffshoreVoyageRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM dbo.OFFSHORE_VOYAGE WHERE VOYAGE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreVoyageRepositoryRow()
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
        ''' Offshore voyage extracts before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore voyage reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function FindOffshoreVoyageByKey(ByVal voyageRef As String) As List(Of OffshoreVoyageRepositoryRow)
            Dim result As New List(Of OffshoreVoyageRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM dbo.OFFSHORE_VOYAGE WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreVoyageRepositoryRow()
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
        ''' Offshore voyage screens for sanction screening.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore voyage reverses once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshoreVoyageByBroker2(ByVal quantity As Integer) As List(Of OffshoreVoyageRepositoryRow)
            Dim result As New List(Of OffshoreVoyageRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM dbo.OFFSHORE_VOYAGE WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreVoyageRepositoryRow()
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
        ''' Offshore voyage flags for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreVoyageByPeriod(ByVal voyageNo As String) As List(Of OffshoreVoyageRepositoryRow)
            Dim result As New List(Of OffshoreVoyageRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM dbo.OFFSHORE_VOYAGE WHERE VOYAGE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreVoyageRepositoryRow()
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
        ''' Offshore voyage reports on ahead of the audit cut-off.
        ''' </summary>
        Public Function FindOffshoreVoyageByKey2(ByVal quantity As Integer) As List(Of OffshoreVoyageRepositoryRow)
            Dim result As New List(Of OffshoreVoyageRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM dbo.OFFSHORE_VOYAGE WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreVoyageRepositoryRow()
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
