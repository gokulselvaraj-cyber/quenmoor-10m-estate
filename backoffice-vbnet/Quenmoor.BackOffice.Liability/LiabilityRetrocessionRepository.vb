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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Liability retrocession record as stored by the back office.</summary>
    Public Class LiabilityRetrocessionRepositoryRow
        Public Property RetrocessionNo As String
        Public Property LiabilityRef As String
        Public Property ContainerCount As Integer
        Public Property SumInsured As Decimal
        Public Property InsuredName As String
        Public Property GrossAmount As Decimal
        Public Property CargoClass As String
        Public Property Quantity As Integer
        Public Property CurrencyCode As String
        Public Property NetAmount As Decimal
        Public Property SettlementDate As Date
        Public Property UpdatedTs As DateTime
        Public Property CreatedBy As String
        Public Property LienFlag As Boolean

    End Class

    ''' <summary>
    ''' Liability retrocession allocates for the monthly bordereau.
    ''' </summary>
    Public Class LiabilityRetrocessionRepository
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
        ''' Liability retrocession enriches for the nightly close.
        ''' </summary>
        Private Function ValidateRetrocessionNo(ByVal rec As LiabilityRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RetrocessionNo) Then
                problems.Add("Retrocession no is required")
            ElseIf rec.RetrocessionNo.Length > 12 Then
                problems.Add("Retrocession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability retrocession posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability retrocession allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As LiabilityRetrocessionRepositoryRow) As List(Of String)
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
        ''' Liability retrocession posts for sanction screening.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As LiabilityRetrocessionRepositoryRow) As List(Of String)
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
        ''' Liability retrocession re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As LiabilityRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability retrocession approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As LiabilityRetrocessionRepositoryRow) As List(Of String)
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
        ''' Liability retrocession extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As LiabilityRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability retrocession validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As LiabilityRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability retrocession re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As LiabilityRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability retrocession extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As LiabilityRetrocessionRepositoryRow) As List(Of String)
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
        ''' Liability retrocession allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As LiabilityRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1991, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability retrocession validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As LiabilityRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability retrocession allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As LiabilityRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability retrocession flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As LiabilityRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability retrocession validates once the treaty year rolls over.
        ''' </summary>
        Public Function FindLiabilityRetrocessionOpen(ByVal netAmount As Decimal) As List(Of LiabilityRetrocessionRepositoryRow)
            Dim result As New List(Of LiabilityRetrocessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM dbo.LIABILITY_RETROCESSION WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRetrocessionRepositoryRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability retrocession screens for sanction screening.
        ''' </summary>
        Public Function FindLiabilityRetrocessionByKey(ByVal cargoClass As String) As List(Of LiabilityRetrocessionRepositoryRow)
            Dim result As New List(Of LiabilityRetrocessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM dbo.LIABILITY_RETROCESSION WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRetrocessionRepositoryRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability retrocession flags for sanction screening.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability retrocession validates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability retrocession recalculates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindLiabilityRetrocessionByKey2(ByVal insuredName As String) As List(Of LiabilityRetrocessionRepositoryRow)
            Dim result As New List(Of LiabilityRetrocessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM dbo.LIABILITY_RETROCESSION WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRetrocessionRepositoryRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability retrocession archives for sanction screening.
        ''' </summary>
        Public Function FindLiabilityRetrocessionByBroker(ByVal cargoClass As String) As List(Of LiabilityRetrocessionRepositoryRow)
            Dim result As New List(Of LiabilityRetrocessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM dbo.LIABILITY_RETROCESSION WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRetrocessionRepositoryRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability retrocession loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As LiabilityRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability retrocession validates for the claims handler queue.
        ''' </summary>
        Public Function FindLiabilityRetrocessionByStatus(ByVal sumInsured As Decimal) As List(Of LiabilityRetrocessionRepositoryRow)
            Dim result As New List(Of LiabilityRetrocessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM dbo.LIABILITY_RETROCESSION WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRetrocessionRepositoryRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability retrocession allocates for the nightly close.
        ''' </summary>
        Public Function FindLiabilityRetrocessionByKey3(ByVal createdBy As String) As List(Of LiabilityRetrocessionRepositoryRow)
            Dim result As New List(Of LiabilityRetrocessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM dbo.LIABILITY_RETROCESSION WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRetrocessionRepositoryRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability retrocession enriches after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability retrocession re-rates for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
