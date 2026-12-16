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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo peril record as stored by the back office.</summary>
    Public Class CargoPerilRepositoryRow
        Public Property PerilNo As String
        Public Property CargoRef As String
        Public Property InsuredName As String
        Public Property PortOfLoading As String
        Public Property StatusCode As String
        Public Property GrossWeightKg As Decimal
        Public Property LineCount As Integer
        Public Property VoyageRef As String
        Public Property CreatedTs As DateTime
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Cargo peril allocates for the claims handler queue.
    ''' </summary>
    Public Class CargoPerilRepository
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
        ''' Cargo peril screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilNo(ByVal rec As CargoPerilRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilNo) Then
                problems.Add("Peril no is required")
            ElseIf rec.PerilNo.Length > 12 Then
                problems.Add("Peril no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo peril archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoPerilRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo peril reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As CargoPerilRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo peril loads for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As CargoPerilRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo peril reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As CargoPerilRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo peril allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As CargoPerilRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo peril reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As CargoPerilRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo peril screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As CargoPerilRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo peril flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As CargoPerilRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2003, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo peril loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As CargoPerilRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo peril allocates for the nightly close.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo peril posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As CargoPerilRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo peril posts for sanction screening.
        ''' </summary>
        Public Function FindCargoPerilByKey(ByVal perilNo As String) As List(Of CargoPerilRepositoryRow)
            Dim result As New List(Of CargoPerilRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, CARGO_REF, INSURED_NAME, PORT_OF_LOADING, STATUS_CODE FROM dbo.CARGO_PERIL WHERE PERIL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoPerilRepositoryRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo peril enriches for sanction screening.
        ''' </summary>
        Public Function FindCargoPerilByKey2(ByVal lineCount As Integer) As List(Of CargoPerilRepositoryRow)
            Dim result As New List(Of CargoPerilRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, CARGO_REF, INSURED_NAME, PORT_OF_LOADING, STATUS_CODE FROM dbo.CARGO_PERIL WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoPerilRepositoryRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo peril posts for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo peril enriches for the monthly bordereau.
        ''' </summary>
        Public Function FindCargoPerilOpen(ByVal ratePct As Decimal) As List(Of CargoPerilRepositoryRow)
            Dim result As New List(Of CargoPerilRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, CARGO_REF, INSURED_NAME, PORT_OF_LOADING, STATUS_CODE FROM dbo.CARGO_PERIL WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoPerilRepositoryRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.StatusCode = rdr.GetString(4)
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
