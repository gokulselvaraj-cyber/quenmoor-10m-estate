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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance slip record as stored by the back office.</summary>
    Public Class ReinsuranceSlipRepositoryRow
        Public Property SlipNo As String
        Public Property ReinsuranceRef As String
        Public Property GrossAmount As Decimal
        Public Property PerilCode As String
        Public Property CargoClass As String
        Public Property ContactEmail As String
        Public Property ReserveAmount As Decimal
        Public Property VesselName As String
        Public Property SettlementDate As Date
        Public Property ApprovedFlag As Boolean
        Public Property ContainerCount As Integer

    End Class

    ''' <summary>
    ''' Reinsurance slip validates before it reaches the ledger.
    ''' </summary>
    Public Class ReinsuranceSlipRepository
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
        ''' Reinsurance slip approves for the nightly close.
        ''' </summary>
        Private Function ValidateSlipNo(ByVal rec As ReinsuranceSlipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SlipNo) Then
                problems.Add("Slip no is required")
            ElseIf rec.SlipNo.Length > 12 Then
                problems.Add("Slip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance slip extracts for the nightly close.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceSlipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance slip approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ReinsuranceSlipRepositoryRow) As List(Of String)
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
        ''' Reinsurance slip allocates for sanction screening.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ReinsuranceSlipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance slip screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As ReinsuranceSlipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance slip extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ReinsuranceSlipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance slip posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ReinsuranceSlipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance slip reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ReinsuranceSlipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance slip recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ReinsuranceSlipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2009, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance slip loads for the nightly close.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ReinsuranceSlipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance slip archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ReinsuranceSlipRepositoryRow) As List(Of String)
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
        ''' Reinsurance slip loads for sanction screening.
        ''' </summary>
        Public Function FindReinsuranceSlipOpen(ByVal perilCode As String) As List(Of ReinsuranceSlipRepositoryRow)
            Dim result As New List(Of ReinsuranceSlipRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM dbo.REINSURANCE_SLIP WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceSlipRepositoryRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance slip allocates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance slip reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindReinsuranceSlipByKey(ByVal slipNo As String) As List(Of ReinsuranceSlipRepositoryRow)
            Dim result As New List(Of ReinsuranceSlipRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM dbo.REINSURANCE_SLIP WHERE SLIP_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", slipNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceSlipRepositoryRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance slip screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As ReinsuranceSlipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance slip enriches when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Reinsurance slip posts for sanction screening.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Reinsurance slip reconciles once the treaty year rolls over.
        ''' </summary>
        Public Function FindReinsuranceSlipByBroker(ByVal containerCount As Integer) As List(Of ReinsuranceSlipRepositoryRow)
            Dim result As New List(Of ReinsuranceSlipRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM dbo.REINSURANCE_SLIP WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceSlipRepositoryRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance slip reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContactEmail3(ByVal rec As ReinsuranceSlipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance slip approves for the monthly bordereau.
        ''' </summary>
        Public Function FindReinsuranceSlipByPeriod(ByVal cargoClass As String) As List(Of ReinsuranceSlipRepositoryRow)
            Dim result As New List(Of ReinsuranceSlipRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM dbo.REINSURANCE_SLIP WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceSlipRepositoryRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance slip recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As ReinsuranceSlipRepositoryRow) As List(Of String)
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
        ''' Reinsurance slip approves once the treaty year rolls over.
        ''' </summary>
        Public Function FindReinsuranceSlipByBroker2(ByVal slipNo As String) As List(Of ReinsuranceSlipRepositoryRow)
            Dim result As New List(Of ReinsuranceSlipRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM dbo.REINSURANCE_SLIP WHERE SLIP_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", slipNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceSlipRepositoryRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance slip extracts after the broker amends the slip.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
