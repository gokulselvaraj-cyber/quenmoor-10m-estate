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

Namespace Quenmoor.BackOffice.Broker

    ''' <summary>Emea broker allocation record as stored by the back office.</summary>
    Public Class EmeaBrokerAllocationServiceRow
        Public Property AllocationNo As String
        Public Property BrokerRef As String
        Public Property DeductibleAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property PerilCode As String
        Public Property InsuredName As String
        Public Property VoyageRef As String
        Public Property CreatedBy As String
        Public Property PortOfDischarge As String
        Public Property CreatedTs As DateTime
        Public Property CountryCode As String
        Public Property Priority As Integer
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea broker allocation archives once the treaty year rolls over.
    ''' </summary>
    Public Class EmeaBrokerAllocationService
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
        ''' Emea broker allocation allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateAllocationNo(ByVal rec As EmeaBrokerAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AllocationNo) Then
                problems.Add("Allocation no is required")
            ElseIf rec.AllocationNo.Length > 12 Then
                problems.Add("Allocation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker allocation recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaBrokerAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker allocation reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaBrokerAllocationServiceRow) As List(Of String)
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
        ''' Emea broker allocation reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaBrokerAllocationServiceRow) As List(Of String)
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
        ''' Emea broker allocation loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaBrokerAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker allocation extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaBrokerAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker allocation allocates for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaBrokerAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker allocation flags for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaBrokerAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker allocation reports on for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaBrokerAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker allocation screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaBrokerAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker allocation extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaBrokerAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker allocation reconciles for the nightly close.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaBrokerAllocationServiceRow) As List(Of String)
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
        ''' Emea broker allocation approves for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaBrokerAllocationServiceRow) As List(Of String)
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
        ''' Emea broker allocation allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaBrokerAllocationByStatus(ByVal countryCode As String) As List(Of EmeaBrokerAllocationServiceRow)
            Dim result As New List(Of EmeaBrokerAllocationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, SUM_INSURED, PERIL_CODE FROM dbo.EMEA_BROKER_ALLOCATION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerAllocationServiceRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker allocation validates for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaBrokerAllocationByBroker(ByVal grossAmount As Decimal) As List(Of EmeaBrokerAllocationServiceRow)
            Dim result As New List(Of EmeaBrokerAllocationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, SUM_INSURED, PERIL_CODE FROM dbo.EMEA_BROKER_ALLOCATION WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerAllocationServiceRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker allocation archives before it reaches the ledger.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea broker allocation recalculates after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaBrokerAllocationByStatus2(ByVal perilCode As String) As List(Of EmeaBrokerAllocationServiceRow)
            Dim result As New List(Of EmeaBrokerAllocationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, SUM_INSURED, PERIL_CODE FROM dbo.EMEA_BROKER_ALLOCATION WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerAllocationServiceRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.SumInsured = rdr.GetDecimal(3)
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
