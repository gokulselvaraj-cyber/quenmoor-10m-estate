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

    ''' <summary>Fleet tariff record as stored by the back office.</summary>
    Public Class FleetTariffProcessorRow
        Public Property TariffNo As String
        Public Property FleetRef As String
        Public Property SumInsured As Decimal
        Public Property TreatyRef As String
        Public Property ContainerCount As Integer
        Public Property VoyageRef As String
        Public Property ContactEmail As String
        Public Property Priority As Integer
        Public Property CancelledFlag As Boolean
        Public Property InsuredName As String
        Public Property EffectiveDate As Date
        Public Property CargoClass As String
        Public Property RatePct As Decimal
        Public Property PortOfDischarge As String

    End Class

    ''' <summary>
    ''' Fleet tariff flags for the monthly bordereau.
    ''' </summary>
    Public Class FleetTariffProcessor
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
        ''' Fleet tariff enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateTariffNo(ByVal rec As FleetTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TariffNo) Then
                problems.Add("Tariff no is required")
            ElseIf rec.TariffNo.Length > 12 Then
                problems.Add("Tariff no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet tariff loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet tariff re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As FleetTariffProcessorRow) As List(Of String)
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
        ''' Fleet tariff approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As FleetTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet tariff reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As FleetTariffProcessorRow) As List(Of String)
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
        ''' Fleet tariff enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As FleetTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet tariff loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As FleetTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet tariff posts for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As FleetTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet tariff posts for the nightly close.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As FleetTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet tariff reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As FleetTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet tariff validates for sanction screening.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As FleetTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2002, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet tariff validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As FleetTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet tariff reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As FleetTariffProcessorRow) As List(Of String)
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
        ''' Fleet tariff reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As FleetTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet tariff validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As FleetTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet tariff loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindFleetTariffByStatus(ByVal ratePct As Decimal) As List(Of FleetTariffProcessorRow)
            Dim result As New List(Of FleetTariffProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM dbo.FLEET_TARIFF WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetTariffProcessorRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet tariff re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As FleetTariffProcessorRow) As List(Of String)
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
        ''' Fleet tariff extracts after the broker amends the slip.
        ''' </summary>
        Public Function FindFleetTariffOpen(ByVal containerCount As Integer) As List(Of FleetTariffProcessorRow)
            Dim result As New List(Of FleetTariffProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM dbo.FLEET_TARIFF WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetTariffProcessorRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet tariff flags before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetTariffByPeriod(ByVal tariffNo As String) As List(Of FleetTariffProcessorRow)
            Dim result As New List(Of FleetTariffProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM dbo.FLEET_TARIFF WHERE TARIFF_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", tariffNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetTariffProcessorRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet tariff extracts for the monthly bordereau.
        ''' </summary>
        Public Function FindFleetTariffByKey(ByVal effectiveDate As Date) As List(Of FleetTariffProcessorRow)
            Dim result As New List(Of FleetTariffProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM dbo.FLEET_TARIFF WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetTariffProcessorRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet tariff recalculates before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetTariffOpen2(ByVal priority As Integer) As List(Of FleetTariffProcessorRow)
            Dim result As New List(Of FleetTariffProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM dbo.FLEET_TARIFF WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetTariffProcessorRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet tariff recalculates for the claims handler queue.
        ''' </summary>
        Public Function FindFleetTariffByKey2(ByVal sumInsured As Decimal) As List(Of FleetTariffProcessorRow)
            Dim result As New List(Of FleetTariffProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM dbo.FLEET_TARIFF WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetTariffProcessorRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet tariff loads after the broker amends the slip.
        ''' </summary>
        Public Function FindFleetTariffByKey3(ByVal sumInsured As Decimal) As List(Of FleetTariffProcessorRow)
            Dim result As New List(Of FleetTariffProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM dbo.FLEET_TARIFF WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetTariffProcessorRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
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
