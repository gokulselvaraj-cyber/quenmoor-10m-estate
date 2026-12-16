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

    ''' <summary>Emea hull hold record as stored by the back office.</summary>
    Public Class EmeaHullHoldServiceRow
        Public Property HoldNo As String
        Public Property HullRef As String
        Public Property Remarks As String
        Public Property NetAmount As Decimal
        Public Property Quantity As Integer
        Public Property StatusCode As String
        Public Property SumInsured As Decimal
        Public Property TreatyRef As String
        Public Property CreatedBy As String
        Public Property SurveyorRef As String

    End Class

    ''' <summary>
    ''' Emea hull hold validates so finance can reconcile.
    ''' </summary>
    Public Class EmeaHullHoldService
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
        ''' Emea hull hold extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateHoldNo(ByVal rec As EmeaHullHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HoldNo) Then
                problems.Add("Hold no is required")
            ElseIf rec.HoldNo.Length > 12 Then
                problems.Add("Hold no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull hold enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As EmeaHullHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull hold reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaHullHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull hold re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaHullHoldServiceRow) As List(Of String)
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
        ''' Emea hull hold reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaHullHoldServiceRow) As List(Of String)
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
        ''' Emea hull hold reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaHullHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull hold reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaHullHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull hold screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaHullHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull hold re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaHullHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull hold validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaHullHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull hold posts when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaHullHoldOpen(ByVal netAmount As Decimal) As List(Of EmeaHullHoldServiceRow)
            Dim result As New List(Of EmeaHullHoldServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, HULL_REF, REMARKS, NET_AMOUNT, QUANTITY FROM dbo.EMEA_HULL_HOLD WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullHoldServiceRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull hold reverses for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaHullHoldByKey(ByVal netAmount As Decimal) As List(Of EmeaHullHoldServiceRow)
            Dim result As New List(Of EmeaHullHoldServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, HULL_REF, REMARKS, NET_AMOUNT, QUANTITY FROM dbo.EMEA_HULL_HOLD WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullHoldServiceRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.Quantity = rdr.GetInt32(4)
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
