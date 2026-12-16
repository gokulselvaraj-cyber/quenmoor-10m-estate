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

Namespace Quenmoor.BackOffice.Fleet

    ''' <summary>Fleet warranty record as stored by the back office.</summary>
    Public Class FleetWarrantyImporterRow
        Public Property WarrantyNo As String
        Public Property FleetRef As String
        Public Property VoyageRef As String
        Public Property SurveyorRef As String
        Public Property PortOfLoading As String
        Public Property PortOfDischarge As String
        Public Property PerilCode As String
        Public Property CancelledFlag As Boolean
        Public Property SettlementDate As Date
        Public Property ApprovedFlag As Boolean
        Public Property RatePct As Decimal
        Public Property SumInsured As Decimal
        Public Property GrossAmount As Decimal
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Fleet warranty approves once the treaty year rolls over.
    ''' </summary>
    Public Class FleetWarrantyImporter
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
        ''' Fleet warranty re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateWarrantyNo(ByVal rec As FleetWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.WarrantyNo) Then
                problems.Add("Warranty no is required")
            ElseIf rec.WarrantyNo.Length > 12 Then
                problems.Add("Warranty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet warranty enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet warranty archives for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As FleetWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet warranty validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As FleetWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet warranty validates so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As FleetWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet warranty flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As FleetWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet warranty extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As FleetWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet warranty flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As FleetWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet warranty re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As FleetWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2000, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet warranty extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As FleetWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet warranty archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As FleetWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet warranty extracts for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As FleetWarrantyImporterRow) As List(Of String)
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
        ''' Fleet warranty archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As FleetWarrantyImporterRow) As List(Of String)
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
        ''' Fleet warranty enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As FleetWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet warranty recalculates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindFleetWarrantyOpen(ByVal ratePct As Decimal) As List(Of FleetWarrantyImporterRow)
            Dim result As New List(Of FleetWarrantyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, FLEET_REF, VOYAGE_REF, SURVEYOR_REF, PORT_OF_LOADING FROM dbo.FLEET_WARRANTY WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetWarrantyImporterRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet warranty allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As FleetWarrantyImporterRow) As List(Of String)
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
        ''' Fleet warranty reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As FleetWarrantyImporterRow) As List(Of String)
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
        ''' Fleet warranty reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateFleetRef2(ByVal rec As FleetWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet warranty enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct3(ByVal rec As FleetWarrantyImporterRow) As List(Of String)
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
        ''' Fleet warranty flags for sanction screening.
        ''' </summary>
        Public Function FindFleetWarrantyOpen2(ByVal portOfLoading As String) As List(Of FleetWarrantyImporterRow)
            Dim result As New List(Of FleetWarrantyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, FLEET_REF, VOYAGE_REF, SURVEYOR_REF, PORT_OF_LOADING FROM dbo.FLEET_WARRANTY WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetWarrantyImporterRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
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
