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

    ''' <summary>Broker cession record as stored by the back office.</summary>
    Public Class BrokerCessionRepositoryRow
        Public Property CessionNo As String
        Public Property BrokerRef As String
        Public Property DeductibleAmount As Decimal
        Public Property Remarks As String
        Public Property ContainerCount As Integer
        Public Property UpdatedTs As DateTime
        Public Property CreatedTs As DateTime
        Public Property LienFlag As Boolean
        Public Property CargoClass As String
        Public Property PerilCode As String
        Public Property StatusCode As String
        Public Property EffectiveDate As Date
        Public Property Quantity As Integer
        Public Property VesselName As String

    End Class

    ''' <summary>
    ''' Broker cession reconciles so finance can reconcile.
    ''' </summary>
    Public Class BrokerCessionRepository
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
        ''' Broker cession recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCessionNo(ByVal rec As BrokerCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CessionNo) Then
                problems.Add("Cession no is required")
            ElseIf rec.CessionNo.Length > 12 Then
                problems.Add("Cession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cession validates for the nightly close.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 10 Then
                problems.Add("Broker ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cession posts for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As BrokerCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cession loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As BrokerCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cession reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As BrokerCessionRepositoryRow) As List(Of String)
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
        ''' Broker cession reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As BrokerCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1992, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cession re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As BrokerCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cession approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As BrokerCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker cession validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As BrokerCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cession re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As BrokerCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cession reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As BrokerCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cession screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As BrokerCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2005, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cession validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As BrokerCessionRepositoryRow) As List(Of String)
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
        ''' Broker cession flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As BrokerCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cession approves after the broker amends the slip.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Broker cession reconciles once the treaty year rolls over.
        ''' </summary>
        Public Function FindBrokerCessionOpen(ByVal brokerRef As String) As List(Of BrokerCessionRepositoryRow)
            Dim result As New List(Of BrokerCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM dbo.BROKER_CESSION WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker cession screens once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker cession extracts when the vessel changes flag.
        ''' </summary>
        Public Function FindBrokerCessionByBroker(ByVal lienFlag As Boolean) As List(Of BrokerCessionRepositoryRow)
            Dim result As New List(Of BrokerCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM dbo.BROKER_CESSION WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker cession recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As BrokerCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cession re-rates for the monthly bordereau.
        ''' </summary>
        Public Function FindBrokerCessionByBroker2(ByVal createdTs As DateTime) As List(Of BrokerCessionRepositoryRow)
            Dim result As New List(Of BrokerCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM dbo.BROKER_CESSION WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker cession screens once the treaty year rolls over.
        ''' </summary>
        Public Function FindBrokerCessionByStatus(ByVal cargoClass As String) As List(Of BrokerCessionRepositoryRow)
            Dim result As New List(Of BrokerCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM dbo.BROKER_CESSION WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker cession reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As BrokerCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cession re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As BrokerCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker cession extracts for sanction screening.
        ''' </summary>
        Public Function FindBrokerCessionByKey(ByVal deductibleAmount As Decimal) As List(Of BrokerCessionRepositoryRow)
            Dim result As New List(Of BrokerCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM dbo.BROKER_CESSION WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker cession allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As BrokerCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
