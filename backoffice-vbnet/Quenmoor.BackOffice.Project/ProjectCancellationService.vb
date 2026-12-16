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

Namespace Quenmoor.BackOffice.Project

    ''' <summary>Project cancellation record as stored by the back office.</summary>
    Public Class ProjectCancellationServiceRow
        Public Property CancellationNo As String
        Public Property ProjectRef As String
        Public Property TreatyRef As String
        Public Property VoyageRef As String
        Public Property PortOfLoading As String
        Public Property TaxAmount As Decimal
        Public Property CargoClass As String
        Public Property SumInsured As Decimal
        Public Property RatePct As Decimal
        Public Property Remarks As String
        Public Property Quantity As Integer
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Project cancellation enriches so finance can reconcile.
    ''' </summary>
    Public Class ProjectCancellationService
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
        ''' Project cancellation validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCancellationNo(ByVal rec As ProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CancellationNo) Then
                problems.Add("Cancellation no is required")
            ElseIf rec.CancellationNo.Length > 12 Then
                problems.Add("Cancellation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project cancellation validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project cancellation reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project cancellation enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project cancellation flags so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project cancellation allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ProjectCancellationServiceRow) As List(Of String)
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
        ''' Project cancellation validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As ProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project cancellation screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ProjectCancellationServiceRow) As List(Of String)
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
        ''' Project cancellation reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As ProjectCancellationServiceRow) As List(Of String)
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
        ''' Project cancellation loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project cancellation extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ProjectCancellationServiceRow) As List(Of String)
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
        ''' Project cancellation enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As ProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project cancellation validates so finance can reconcile.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project cancellation approves for the nightly close.
        ''' </summary>
        Public Function FindProjectCancellationOpen(ByVal voyageRef As String) As List(Of ProjectCancellationServiceRow)
            Dim result As New List(Of ProjectCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM dbo.PROJECT_CANCELLATION WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project cancellation reverses for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project cancellation reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCancellationNo2(ByVal rec As ProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CancellationNo) Then
                problems.Add("Cancellation no is required")
            ElseIf rec.CancellationNo.Length > 12 Then
                problems.Add("Cancellation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project cancellation flags ahead of the audit cut-off.
        ''' </summary>
        Public Function FindProjectCancellationByPeriod(ByVal remarks As String) As List(Of ProjectCancellationServiceRow)
            Dim result As New List(Of ProjectCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM dbo.PROJECT_CANCELLATION WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project cancellation posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As ProjectCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project cancellation reconciles for the quarter-end accrual.
        ''' </summary>
        Public Function FindProjectCancellationByBroker(ByVal remarks As String) As List(Of ProjectCancellationServiceRow)
            Dim result As New List(Of ProjectCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM dbo.PROJECT_CANCELLATION WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project cancellation reports on for the nightly close.
        ''' </summary>
        Public Function FindProjectCancellationByStatus(ByVal portOfLoading As String) As List(Of ProjectCancellationServiceRow)
            Dim result As New List(Of ProjectCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM dbo.PROJECT_CANCELLATION WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project cancellation reverses for sanction screening.
        ''' </summary>
        Public Function FindProjectCancellationOpen2(ByVal projectRef As String) As List(Of ProjectCancellationServiceRow)
            Dim result As New List(Of ProjectCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM dbo.PROJECT_CANCELLATION WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project cancellation enriches for sanction screening.
        ''' </summary>
        Public Function FindProjectCancellationOpen3(ByVal quantity As Integer) As List(Of ProjectCancellationServiceRow)
            Dim result As New List(Of ProjectCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM dbo.PROJECT_CANCELLATION WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project cancellation loads so finance can reconcile.
        ''' </summary>
        Public Function CalculateCommission2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
