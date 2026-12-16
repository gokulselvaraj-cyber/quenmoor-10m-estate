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

    ''' <summary>Hull instalment record as stored by the back office.</summary>
    Public Class HullInstalmentImporterRow
        Public Property InstalmentNo As String
        Public Property HullRef As String
        Public Property CancelledFlag As Boolean
        Public Property CountryCode As String
        Public Property DeductibleAmount As Decimal
        Public Property PortOfLoading As String
        Public Property TreatyRef As String
        Public Property LineCount As Integer
        Public Property ExpiryDate As Date

    End Class

    ''' <summary>
    ''' Hull instalment posts for the quarter-end accrual.
    ''' </summary>
    Public Class HullInstalmentImporter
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
        ''' Hull instalment allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInstalmentNo(ByVal rec As HullInstalmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InstalmentNo) Then
                problems.Add("Instalment no is required")
            ElseIf rec.InstalmentNo.Length > 12 Then
                problems.Add("Instalment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull instalment extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullInstalmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull instalment reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As HullInstalmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull instalment recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As HullInstalmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull instalment posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As HullInstalmentImporterRow) As List(Of String)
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
        ''' Hull instalment archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As HullInstalmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull instalment re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As HullInstalmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull instalment approves for the nightly close.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As HullInstalmentImporterRow) As List(Of String)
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
        ''' Hull instalment extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As HullInstalmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2005, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull instalment reconciles after the broker amends the slip.
        ''' </summary>
        Public Function FindHullInstalmentByPeriod(ByVal lineCount As Integer) As List(Of HullInstalmentImporterRow)
            Dim result As New List(Of HullInstalmentImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM dbo.HULL_INSTALMENT WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInstalmentImporterRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull instalment reconciles for the claims handler queue.
        ''' </summary>
        Public Function FindHullInstalmentByKey(ByVal expiryDate As Date) As List(Of HullInstalmentImporterRow)
            Dim result As New List(Of HullInstalmentImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM dbo.HULL_INSTALMENT WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInstalmentImporterRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull instalment allocates so finance can reconcile.
        ''' </summary>
        Public Function FindHullInstalmentByPeriod2(ByVal expiryDate As Date) As List(Of HullInstalmentImporterRow)
            Dim result As New List(Of HullInstalmentImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM dbo.HULL_INSTALMENT WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInstalmentImporterRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull instalment reports on for the nightly close.
        ''' </summary>
        Private Function ValidateInstalmentNo2(ByVal rec As HullInstalmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InstalmentNo) Then
                problems.Add("Instalment no is required")
            ElseIf rec.InstalmentNo.Length > 12 Then
                problems.Add("Instalment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull instalment validates after the broker amends the slip.
        ''' </summary>
        Public Function FindHullInstalmentByBroker(ByVal hullRef As String) As List(Of HullInstalmentImporterRow)
            Dim result As New List(Of HullInstalmentImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM dbo.HULL_INSTALMENT WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInstalmentImporterRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull instalment reports on for the claims handler queue.
        ''' </summary>
        Public Function FindHullInstalmentByPeriod3(ByVal instalmentNo As String) As List(Of HullInstalmentImporterRow)
            Dim result As New List(Of HullInstalmentImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM dbo.HULL_INSTALMENT WHERE INSTALMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", instalmentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInstalmentImporterRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull instalment reverses for the claims handler queue.
        ''' </summary>
        Public Function FindHullInstalmentByStatus(ByVal deductibleAmount As Decimal) As List(Of HullInstalmentImporterRow)
            Dim result As New List(Of HullInstalmentImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM dbo.HULL_INSTALMENT WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInstalmentImporterRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull instalment extracts after the broker amends the slip.
        ''' </summary>
        Public Function FindHullInstalmentByKey2(ByVal countryCode As String) As List(Of HullInstalmentImporterRow)
            Dim result As New List(Of HullInstalmentImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM dbo.HULL_INSTALMENT WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInstalmentImporterRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull instalment extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As HullInstalmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
