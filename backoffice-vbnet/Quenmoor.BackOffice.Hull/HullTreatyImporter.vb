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

    ''' <summary>Hull treaty record as stored by the back office.</summary>
    Public Class HullTreatyImporterRow
        Public Property TreatyNo As String
        Public Property HullRef As String
        Public Property SumInsured As Decimal
        Public Property SettlementDate As Date
        Public Property PerilCode As String
        Public Property PortOfLoading As String
        Public Property InsuredName As String
        Public Property ReserveAmount As Decimal
        Public Property ContainerCount As Integer
        Public Property ApprovedFlag As Boolean

    End Class

    ''' <summary>
    ''' Hull treaty reconciles when the vessel changes flag.
    ''' </summary>
    Public Class HullTreatyImporter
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
        ''' Hull treaty reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyNo(ByVal rec As HullTreatyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyNo) Then
                problems.Add("Treaty no is required")
            ElseIf rec.TreatyNo.Length > 12 Then
                problems.Add("Treaty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull treaty reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullTreatyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull treaty loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As HullTreatyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull treaty archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As HullTreatyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1993, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull treaty posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As HullTreatyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull treaty screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As HullTreatyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull treaty recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As HullTreatyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull treaty loads for sanction screening.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As HullTreatyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull treaty screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As HullTreatyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull treaty validates for the nightly close.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As HullTreatyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull treaty recalculates for the nightly close.
        ''' </summary>
        Public Function FindHullTreatyByKey(ByVal settlementDate As Date) As List(Of HullTreatyImporterRow)
            Dim result As New List(Of HullTreatyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM dbo.HULL_TREATY WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullTreatyImporterRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull treaty reverses when the surveyor report arrives.
        ''' </summary>
        Public Function FindHullTreatyByStatus(ByVal hullRef As String) As List(Of HullTreatyImporterRow)
            Dim result As New List(Of HullTreatyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM dbo.HULL_TREATY WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullTreatyImporterRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.PerilCode = rdr.GetString(4)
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
