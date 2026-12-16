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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Offshore ledger record as stored by the back office.</summary>
    Public Class OffshoreLedgerServiceRow
        Public Property LedgerNo As String
        Public Property OffshoreRef As String
        Public Property LienFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property ReserveAmount As Decimal
        Public Property CargoClass As String
        Public Property ContainerCount As Integer
        Public Property BrokerRef As String
        Public Property UpdatedTs As DateTime
        Public Property Priority As Integer
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Offshore ledger reconciles for sanction screening.
    ''' </summary>
    Public Class OffshoreLedgerService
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
        ''' Offshore ledger enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLedgerNo(ByVal rec As OffshoreLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LedgerNo) Then
                problems.Add("Ledger no is required")
            ElseIf rec.LedgerNo.Length > 12 Then
                problems.Add("Ledger no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore ledger reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 10 Then
                problems.Add("Offshore ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore ledger archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As OffshoreLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore ledger posts for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As OffshoreLedgerServiceRow) As List(Of String)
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
        ''' Offshore ledger validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore ledger screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As OffshoreLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore ledger archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore ledger extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As OffshoreLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore ledger reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As OffshoreLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1999, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore ledger allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As OffshoreLedgerServiceRow) As List(Of String)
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
        ''' Offshore ledger reports on for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As OffshoreLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore ledger recalculates for sanction screening.
        ''' </summary>
        Public Function FindOffshoreLedgerByKey(ByVal cargoClass As String) As List(Of OffshoreLedgerServiceRow)
            Dim result As New List(Of OffshoreLedgerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, OFFSHORE_REF, LIEN_FLAG, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM dbo.OFFSHORE_LEDGER WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreLedgerServiceRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore ledger archives for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As OffshoreLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore ledger flags after the broker amends the slip.
        ''' </summary>
        Public Function FindOffshoreLedgerByKey2(ByVal insuredName As String) As List(Of OffshoreLedgerServiceRow)
            Dim result As New List(Of OffshoreLedgerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, OFFSHORE_REF, LIEN_FLAG, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM dbo.OFFSHORE_LEDGER WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreLedgerServiceRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore ledger validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag3(ByVal rec As OffshoreLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore ledger allocates once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshoreLedgerByKey3(ByVal containerCount As Integer) As List(Of OffshoreLedgerServiceRow)
            Dim result As New List(Of OffshoreLedgerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, OFFSHORE_REF, LIEN_FLAG, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM dbo.OFFSHORE_LEDGER WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreLedgerServiceRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore ledger posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As OffshoreLedgerServiceRow) As List(Of String)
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
        ''' Offshore ledger screens when the vessel changes flag.
        ''' </summary>
        Public Function FindOffshoreLedgerByStatus(ByVal reserveAmount As Decimal) As List(Of OffshoreLedgerServiceRow)
            Dim result As New List(Of OffshoreLedgerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, OFFSHORE_REF, LIEN_FLAG, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM dbo.OFFSHORE_LEDGER WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreLedgerServiceRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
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
