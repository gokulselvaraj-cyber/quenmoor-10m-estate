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

    ''' <summary>Emea project port record as stored by the back office.</summary>
    Public Class EmeaProjectPortServiceRow
        Public Property PortNo As String
        Public Property ProjectRef As String
        Public Property DeductibleAmount As Decimal
        Public Property GrossWeightKg As Decimal
        Public Property CargoClass As String
        Public Property Remarks As String
        Public Property UpdatedTs As DateTime
        Public Property CountryCode As String
        Public Property RatePct As Decimal
        Public Property NetAmount As Decimal
        Public Property CreatedBy As String
        Public Property PortOfDischarge As String
        Public Property CreatedTs As DateTime

    End Class

    ''' <summary>
    ''' Emea project port re-rates after the broker amends the slip.
    ''' </summary>
    Public Class EmeaProjectPortService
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
        ''' Emea project port reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortNo(ByVal rec As EmeaProjectPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortNo) Then
                problems.Add("Port no is required")
            ElseIf rec.PortNo.Length > 12 Then
                problems.Add("Port no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project port re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As EmeaProjectPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 10 Then
                problems.Add("Project ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project port validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaProjectPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project port archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaProjectPortServiceRow) As List(Of String)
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
        ''' Emea project port posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaProjectPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project port reverses for the nightly close.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaProjectPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project port validates for sanction screening.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaProjectPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2001, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project port re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaProjectPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project port recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaProjectPortServiceRow) As List(Of String)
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
        ''' Emea project port loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaProjectPortServiceRow) As List(Of String)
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
        ''' Emea project port recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaProjectPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project port reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaProjectPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project port validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaProjectPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project port reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaProjectPortOpen(ByVal countryCode As String) As List(Of EmeaProjectPortServiceRow)
            Dim result As New List(Of EmeaProjectPortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, CARGO_CLASS FROM dbo.EMEA_PROJECT_PORT WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectPortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project port loads for the nightly close.
        ''' </summary>
        Public Function FindEmeaProjectPortByStatus(ByVal projectRef As String) As List(Of EmeaProjectPortServiceRow)
            Dim result As New List(Of EmeaProjectPortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, CARGO_CLASS FROM dbo.EMEA_PROJECT_PORT WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectPortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project port flags when the vessel changes flag.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea project port screens after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaProjectPortByKey(ByVal updatedTs As DateTime) As List(Of EmeaProjectPortServiceRow)
            Dim result As New List(Of EmeaProjectPortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, CARGO_CLASS FROM dbo.EMEA_PROJECT_PORT WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectPortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project port reverses for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaProjectPortByPeriod(ByVal projectRef As String) As List(Of EmeaProjectPortServiceRow)
            Dim result As New List(Of EmeaProjectPortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, CARGO_CLASS FROM dbo.EMEA_PROJECT_PORT WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectPortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project port reverses when the vessel changes flag.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea project port re-rates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea project port flags for sanction screening.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea project port flags so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaProjectPortByStatus2(ByVal netAmount As Decimal) As List(Of EmeaProjectPortServiceRow)
            Dim result As New List(Of EmeaProjectPortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, CARGO_CLASS FROM dbo.EMEA_PROJECT_PORT WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectPortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.CargoClass = rdr.GetString(4)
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
