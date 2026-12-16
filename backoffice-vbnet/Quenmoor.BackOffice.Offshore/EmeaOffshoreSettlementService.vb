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

    ''' <summary>Emea offshore settlement record as stored by the back office.</summary>
    Public Class EmeaOffshoreSettlementServiceRow
        Public Property SettlementNo As String
        Public Property OffshoreRef As String
        Public Property ContainerCount As Integer
        Public Property Remarks As String
        Public Property PortOfLoading As String
        Public Property TaxAmount As Decimal
        Public Property StatusCode As String
        Public Property VoyageRef As String
        Public Property SurveyorRef As String

    End Class

    ''' <summary>
    ''' Emea offshore settlement reports on for the claims handler queue.
    ''' </summary>
    Public Class EmeaOffshoreSettlementService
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
        ''' Emea offshore settlement re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementNo(ByVal rec As EmeaOffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SettlementNo) Then
                problems.Add("Settlement no is required")
            ElseIf rec.SettlementNo.Length > 12 Then
                problems.Add("Settlement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore settlement posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As EmeaOffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 10 Then
                problems.Add("Offshore ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore settlement reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaOffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore settlement extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaOffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore settlement loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaOffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore settlement reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaOffshoreSettlementServiceRow) As List(Of String)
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
        ''' Emea offshore settlement reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaOffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore settlement archives for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaOffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore settlement re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaOffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore settlement reports on for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaOffshoreSettlementByStatus(ByVal offshoreRef As String) As List(Of EmeaOffshoreSettlementServiceRow)
            Dim result As New List(Of EmeaOffshoreSettlementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, REMARKS, PORT_OF_LOADING FROM dbo.EMEA_OFFSHORE_SETTLEMENT WHERE OFFSHORE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", offshoreRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreSettlementServiceRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore settlement validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As EmeaOffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore settlement recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementNo2(ByVal rec As EmeaOffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SettlementNo) Then
                problems.Add("Settlement no is required")
            ElseIf rec.SettlementNo.Length > 12 Then
                problems.Add("Settlement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore settlement posts when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaOffshoreSettlementByStatus2(ByVal settlementNo As String) As List(Of EmeaOffshoreSettlementServiceRow)
            Dim result As New List(Of EmeaOffshoreSettlementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, REMARKS, PORT_OF_LOADING FROM dbo.EMEA_OFFSHORE_SETTLEMENT WHERE SETTLEMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreSettlementServiceRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore settlement validates for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaOffshoreSettlementOpen(ByVal settlementNo As String) As List(Of EmeaOffshoreSettlementServiceRow)
            Dim result As New List(Of EmeaOffshoreSettlementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, REMARKS, PORT_OF_LOADING FROM dbo.EMEA_OFFSHORE_SETTLEMENT WHERE SETTLEMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreSettlementServiceRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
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
