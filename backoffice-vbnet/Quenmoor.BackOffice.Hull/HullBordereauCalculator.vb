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

    ''' <summary>Hull bordereau record as stored by the back office.</summary>
    Public Class HullBordereauCalculatorRow
        Public Property BordereauNo As String
        Public Property HullRef As String
        Public Property Quantity As Integer
        Public Property CountryCode As String
        Public Property CancelledFlag As Boolean
        Public Property ContactEmail As String
        Public Property StatusCode As String
        Public Property TaxAmount As Decimal
        Public Property CreatedTs As DateTime
        Public Property CurrencyCode As String
        Public Property Priority As Integer
        Public Property PortOfLoading As String

    End Class

    ''' <summary>
    ''' Hull bordereau approves for sanction screening.
    ''' </summary>
    Public Class HullBordereauCalculator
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
        ''' Hull bordereau re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBordereauNo(ByVal rec As HullBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BordereauNo) Then
                problems.Add("Bordereau no is required")
            ElseIf rec.BordereauNo.Length > 12 Then
                problems.Add("Bordereau no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull bordereau allocates for the nightly close.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull bordereau reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As HullBordereauCalculatorRow) As List(Of String)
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
        ''' Hull bordereau re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As HullBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull bordereau extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As HullBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull bordereau flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As HullBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull bordereau archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As HullBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull bordereau approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As HullBordereauCalculatorRow) As List(Of String)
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
        ''' Hull bordereau archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As HullBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2004, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull bordereau flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As HullBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull bordereau enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As HullBordereauCalculatorRow) As List(Of String)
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
        ''' Hull bordereau loads for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As HullBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull bordereau reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function FindHullBordereauByKey(ByVal contactEmail As String) As List(Of HullBordereauCalculatorRow)
            Dim result As New List(Of HullBordereauCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM dbo.HULL_BORDEREAU WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullBordereauCalculatorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull bordereau allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindHullBordereauOpen(ByVal priority As Integer) As List(Of HullBordereauCalculatorRow)
            Dim result As New List(Of HullBordereauCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM dbo.HULL_BORDEREAU WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullBordereauCalculatorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull bordereau allocates so finance can reconcile.
        ''' </summary>
        Public Function FindHullBordereauByBroker(ByVal quantity As Integer) As List(Of HullBordereauCalculatorRow)
            Dim result As New List(Of HullBordereauCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM dbo.HULL_BORDEREAU WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullBordereauCalculatorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull bordereau flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateHullRef2(ByVal rec As HullBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull bordereau loads for the monthly bordereau.
        ''' </summary>
        Public Function FindHullBordereauByStatus(ByVal bordereauNo As String) As List(Of HullBordereauCalculatorRow)
            Dim result As New List(Of HullBordereauCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM dbo.HULL_BORDEREAU WHERE BORDEREAU_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", bordereauNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullBordereauCalculatorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.CountryCode = rdr.GetString(3)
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
