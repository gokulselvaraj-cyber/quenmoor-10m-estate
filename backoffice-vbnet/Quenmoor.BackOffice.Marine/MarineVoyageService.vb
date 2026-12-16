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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Marine voyage record as stored by the back office.</summary>
    Public Class MarineVoyageServiceRow
        Public Property VoyageNo As String
        Public Property MarineRef As String
        Public Property LineCount As Integer
        Public Property CountryCode As String
        Public Property Priority As Integer
        Public Property CargoClass As String
        Public Property PerilCode As String
        Public Property TaxAmount As Decimal
        Public Property ContainerCount As Integer
        Public Property UpdatedTs As DateTime
        Public Property TreatyRef As String
        Public Property ContactEmail As String
        Public Property NetAmount As Decimal

    End Class

    ''' <summary>
    ''' Marine voyage posts when the vessel changes flag.
    ''' </summary>
    Public Class MarineVoyageService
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
        ''' Marine voyage recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVoyageNo(ByVal rec As MarineVoyageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageNo) Then
                problems.Add("Voyage no is required")
            ElseIf rec.VoyageNo.Length > 12 Then
                problems.Add("Voyage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine voyage screens for the nightly close.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineVoyageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine voyage recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As MarineVoyageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine voyage re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As MarineVoyageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine voyage re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As MarineVoyageServiceRow) As List(Of String)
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
        ''' Marine voyage loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As MarineVoyageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine voyage screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As MarineVoyageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine voyage allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As MarineVoyageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine voyage extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As MarineVoyageServiceRow) As List(Of String)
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
        ''' Marine voyage reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As MarineVoyageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine voyage reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As MarineVoyageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine voyage flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As MarineVoyageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine voyage loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As MarineVoyageServiceRow) As List(Of String)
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
        ''' Marine voyage reports on before it reaches the ledger.
        ''' </summary>
        Public Function FindMarineVoyageByPeriod(ByVal updatedTs As DateTime) As List(Of MarineVoyageServiceRow)
            Dim result As New List(Of MarineVoyageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM dbo.MARINE_VOYAGE WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineVoyageServiceRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine voyage reverses before it reaches the ledger.
        ''' </summary>
        Public Function FindMarineVoyageByStatus(ByVal priority As Integer) As List(Of MarineVoyageServiceRow)
            Dim result As New List(Of MarineVoyageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM dbo.MARINE_VOYAGE WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineVoyageServiceRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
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
