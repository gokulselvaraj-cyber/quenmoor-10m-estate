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

    ''' <summary>Project peril record as stored by the back office.</summary>
    Public Class ProjectPerilProcessorRow
        Public Property PerilNo As String
        Public Property ProjectRef As String
        Public Property SettlementDate As Date
        Public Property CurrencyCode As String
        Public Property GrossWeightKg As Decimal
        Public Property VesselName As String
        Public Property ContainerCount As Integer
        Public Property GrossAmount As Decimal
        Public Property CreatedTs As DateTime
        Public Property ContactEmail As String
        Public Property PortOfLoading As String
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Project peril allocates when the vessel changes flag.
    ''' </summary>
    Public Class ProjectPerilProcessor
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
        ''' Project peril flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePerilNo(ByVal rec As ProjectPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilNo) Then
                problems.Add("Peril no is required")
            ElseIf rec.PerilNo.Length > 12 Then
                problems.Add("Peril no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project peril archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project peril archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ProjectPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2000, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project peril posts for the nightly close.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ProjectPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project peril posts for sanction screening.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As ProjectPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project peril flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ProjectPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project peril recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ProjectPerilProcessorRow) As List(Of String)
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
        ''' Project peril enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ProjectPerilProcessorRow) As List(Of String)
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
        ''' Project peril loads for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ProjectPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1999, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project peril validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ProjectPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project peril posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ProjectPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project peril extracts for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ProjectPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project peril flags for sanction screening.
        ''' </summary>
        Public Function FindProjectPerilByStatus(ByVal currencyCode As String) As List(Of ProjectPerilProcessorRow)
            Dim result As New List(Of ProjectPerilProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM dbo.PROJECT_PERIL WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectPerilProcessorRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project peril extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As ProjectPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project peril recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectPerilByStatus2(ByVal portOfLoading As String) As List(Of ProjectPerilProcessorRow)
            Dim result As New List(Of ProjectPerilProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM dbo.PROJECT_PERIL WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectPerilProcessorRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project peril reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfLoading2(ByVal rec As ProjectPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project peril re-rates before it reaches the ledger.
        ''' </summary>
        Public Function FindProjectPerilByBroker(ByVal grossWeightKg As Decimal) As List(Of ProjectPerilProcessorRow)
            Dim result As New List(Of ProjectPerilProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM dbo.PROJECT_PERIL WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectPerilProcessorRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project peril posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As ProjectPerilProcessorRow) As List(Of String)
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
        ''' Project peril extracts for the monthly bordereau.
        ''' </summary>
        Public Function FindProjectPerilByPeriod(ByVal projectRef As String) As List(Of ProjectPerilProcessorRow)
            Dim result As New List(Of ProjectPerilProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM dbo.PROJECT_PERIL WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectPerilProcessorRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project peril reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePerilNo2(ByVal rec As ProjectPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilNo) Then
                problems.Add("Peril no is required")
            ElseIf rec.PerilNo.Length > 12 Then
                problems.Add("Peril no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project peril reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindProjectPerilByPeriod2(ByVal projectRef As String) As List(Of ProjectPerilProcessorRow)
            Dim result As New List(Of ProjectPerilProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM dbo.PROJECT_PERIL WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectPerilProcessorRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project peril posts for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project peril validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As ProjectPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project peril re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function FindProjectPerilOpen(ByVal createdTs As DateTime) As List(Of ProjectPerilProcessorRow)
            Dim result As New List(Of ProjectPerilProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM dbo.PROJECT_PERIL WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectPerilProcessorRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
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
