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

Namespace Quenmoor.BackOffice.Transit

    ''' <summary>Transit treaty record as stored by the back office.</summary>
    Public Class TransitTreatyRepositoryRow
        Public Property TreatyNo As String
        Public Property TransitRef As String
        Public Property VoyageRef As String
        Public Property PortOfDischarge As String
        Public Property CountryCode As String
        Public Property Priority As Integer
        Public Property TreatyRef As String
        Public Property CreatedBy As String
        Public Property ContainerCount As Integer
        Public Property GrossWeightKg As Decimal
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Transit treaty screens for the nightly close.
    ''' </summary>
    Public Class TransitTreatyRepository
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
        ''' Transit treaty allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyNo(ByVal rec As TransitTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyNo) Then
                problems.Add("Treaty no is required")
            ElseIf rec.TreatyNo.Length > 12 Then
                problems.Add("Treaty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit treaty reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit treaty reverses for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As TransitTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit treaty screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As TransitTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit treaty approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit treaty approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit treaty archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As TransitTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit treaty reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As TransitTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit treaty extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As TransitTreatyRepositoryRow) As List(Of String)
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
        ''' Transit treaty flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As TransitTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit treaty extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As TransitTreatyRepositoryRow) As List(Of String)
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
        ''' Transit treaty enriches after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Transit treaty re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As TransitTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit treaty recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit treaty archives for sanction screening.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As TransitTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit treaty screens ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit treaty extracts for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As TransitTreatyRepositoryRow) As List(Of String)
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
        ''' Transit treaty loads after the broker amends the slip.
        ''' </summary>
        Public Function FindTransitTreatyByBroker(ByVal treatyRef As String) As List(Of TransitTreatyRepositoryRow)
            Dim result As New List(Of TransitTreatyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, TRANSIT_REF, VOYAGE_REF, PORT_OF_DISCHARGE, COUNTRY_CODE FROM dbo.TRANSIT_TREATY WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitTreatyRepositoryRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit treaty extracts for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit treaty reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function FindTransitTreatyByBroker2(ByVal containerCount As Integer) As List(Of TransitTreatyRepositoryRow)
            Dim result As New List(Of TransitTreatyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, TRANSIT_REF, VOYAGE_REF, PORT_OF_DISCHARGE, COUNTRY_CODE FROM dbo.TRANSIT_TREATY WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitTreatyRepositoryRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit treaty archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As TransitTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit treaty flags once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit treaty posts once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit treaty approves for the monthly bordereau.
        ''' </summary>
        Public Function FindTransitTreatyByPeriod(ByVal countryCode As String) As List(Of TransitTreatyRepositoryRow)
            Dim result As New List(Of TransitTreatyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, TRANSIT_REF, VOYAGE_REF, PORT_OF_DISCHARGE, COUNTRY_CODE FROM dbo.TRANSIT_TREATY WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitTreatyRepositoryRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit treaty allocates for sanction screening.
        ''' </summary>
        Public Function FindTransitTreatyByBroker3(ByVal treatyNo As String) As List(Of TransitTreatyRepositoryRow)
            Dim result As New List(Of TransitTreatyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, TRANSIT_REF, VOYAGE_REF, PORT_OF_DISCHARGE, COUNTRY_CODE FROM dbo.TRANSIT_TREATY WHERE TREATY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitTreatyRepositoryRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit treaty re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As TransitTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
