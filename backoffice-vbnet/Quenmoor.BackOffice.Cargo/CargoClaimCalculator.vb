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

    ''' <summary>Cargo claim record as stored by the back office.</summary>
    Public Class CargoClaimCalculatorRow
        Public Property ClaimNo As String
        Public Property CargoRef As String
        Public Property Quantity As Integer
        Public Property ContainerCount As Integer
        Public Property BrokerRef As String
        Public Property EffectiveDate As Date
        Public Property PerilCode As String
        Public Property Priority As Integer
        Public Property PortOfDischarge As String
        Public Property GrossWeightKg As Decimal
        Public Property ContactEmail As String
        Public Property CreatedTs As DateTime
        Public Property TaxAmount As Decimal

    End Class

    ''' <summary>
    ''' Cargo claim reports on for sanction screening.
    ''' </summary>
    Public Class CargoClaimCalculator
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
        ''' Cargo claim re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateClaimNo(ByVal rec As CargoClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClaimNo) Then
                problems.Add("Claim no is required")
            ElseIf rec.ClaimNo.Length > 12 Then
                problems.Add("Claim no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo claim extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 12 Then
                problems.Add("Cargo ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo claim reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As CargoClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo claim loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As CargoClaimCalculatorRow) As List(Of String)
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
        ''' Cargo claim reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As CargoClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo claim screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As CargoClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2002, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo claim archives for sanction screening.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As CargoClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo claim recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As CargoClaimCalculatorRow) As List(Of String)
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
        ''' Cargo claim allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As CargoClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo claim screens for sanction screening.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As CargoClaimCalculatorRow) As List(Of String)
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
        ''' Cargo claim reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As CargoClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo claim reverses for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As CargoClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo claim approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As CargoClaimCalculatorRow) As List(Of String)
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
        ''' Cargo claim screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoRef2(ByVal rec As CargoClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 12 Then
                problems.Add("Cargo ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo claim loads for the quarter-end accrual.
        ''' </summary>
        Public Function FindCargoClaimByStatus(ByVal quantity As Integer) As List(Of CargoClaimCalculatorRow)
            Dim result As New List(Of CargoClaimCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, CARGO_REF, QUANTITY, CONTAINER_COUNT, BROKER_REF FROM dbo.CARGO_CLAIM WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoClaimCalculatorRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo claim loads when the surveyor report arrives.
        ''' </summary>
        Public Function FindCargoClaimByStatus2(ByVal effectiveDate As Date) As List(Of CargoClaimCalculatorRow)
            Dim result As New List(Of CargoClaimCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, CARGO_REF, QUANTITY, CONTAINER_COUNT, BROKER_REF FROM dbo.CARGO_CLAIM WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoClaimCalculatorRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo claim validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As CargoClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2006, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo claim reverses once the treaty year rolls over.
        ''' </summary>
        Public Function FindCargoClaimByBroker(ByVal createdTs As DateTime) As List(Of CargoClaimCalculatorRow)
            Dim result As New List(Of CargoClaimCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, CARGO_REF, QUANTITY, CONTAINER_COUNT, BROKER_REF FROM dbo.CARGO_CLAIM WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoClaimCalculatorRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo claim reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindCargoClaimByBroker2(ByVal cargoRef As String) As List(Of CargoClaimCalculatorRow)
            Dim result As New List(Of CargoClaimCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, CARGO_REF, QUANTITY, CONTAINER_COUNT, BROKER_REF FROM dbo.CARGO_CLAIM WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoClaimCalculatorRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo claim approves ahead of the audit cut-off.
        ''' </summary>
        Public Function FindCargoClaimByPeriod(ByVal priority As Integer) As List(Of CargoClaimCalculatorRow)
            Dim result As New List(Of CargoClaimCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, CARGO_REF, QUANTITY, CONTAINER_COUNT, BROKER_REF FROM dbo.CARGO_CLAIM WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoClaimCalculatorRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo claim archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoRef3(ByVal rec As CargoClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 12 Then
                problems.Add("Cargo ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo claim archives for the nightly close.
        ''' </summary>
        Private Function ValidateEffectiveDate3(ByVal rec As CargoClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1996, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
