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

    ''' <summary>Fleet clause record as stored by the back office.</summary>
    Public Class FleetClauseRepositoryRow
        Public Property ClauseNo As String
        Public Property FleetRef As String
        Public Property CurrencyCode As String
        Public Property InsuredName As String
        Public Property Quantity As Integer
        Public Property VesselName As String
        Public Property CancelledFlag As Boolean
        Public Property LineCount As Integer
        Public Property StatusCode As String
        Public Property PortOfDischarge As String
        Public Property CreatedTs As DateTime
        Public Property ContainerCount As Integer
        Public Property ApprovedFlag As Boolean

    End Class

    ''' <summary>
    ''' Fleet clause approves once the treaty year rolls over.
    ''' </summary>
    Public Class FleetClauseRepository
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
        ''' Fleet clause flags for sanction screening.
        ''' </summary>
        Private Function ValidateClauseNo(ByVal rec As FleetClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClauseNo) Then
                problems.Add("Clause no is required")
            ElseIf rec.ClauseNo.Length > 12 Then
                problems.Add("Clause no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet clause re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet clause archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As FleetClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet clause flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As FleetClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet clause recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As FleetClauseRepositoryRow) As List(Of String)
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
        ''' Fleet clause approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As FleetClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet clause recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As FleetClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet clause screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As FleetClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet clause reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As FleetClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet clause reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As FleetClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet clause loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As FleetClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet clause approves for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As FleetClauseRepositoryRow) As List(Of String)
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
        ''' Fleet clause recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As FleetClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet clause reports on after the broker amends the slip.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet clause loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As FleetClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet clause extracts for the quarter-end accrual.
        ''' </summary>
        Public Function FindFleetClauseOpen(ByVal quantity As Integer) As List(Of FleetClauseRepositoryRow)
            Dim result As New List(Of FleetClauseRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM dbo.FLEET_CLAUSE WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetClauseRepositoryRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet clause recalculates when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetClauseByPeriod(ByVal currencyCode As String) As List(Of FleetClauseRepositoryRow)
            Dim result As New List(Of FleetClauseRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM dbo.FLEET_CLAUSE WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetClauseRepositoryRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet clause extracts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindFleetClauseByBroker(ByVal quantity As Integer) As List(Of FleetClauseRepositoryRow)
            Dim result As New List(Of FleetClauseRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM dbo.FLEET_CLAUSE WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetClauseRepositoryRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet clause loads when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetClauseOpen2(ByVal containerCount As Integer) As List(Of FleetClauseRepositoryRow)
            Dim result As New List(Of FleetClauseRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM dbo.FLEET_CLAUSE WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetClauseRepositoryRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet clause approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateClauseNo2(ByVal rec As FleetClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClauseNo) Then
                problems.Add("Clause no is required")
            ElseIf rec.ClauseNo.Length > 12 Then
                problems.Add("Clause no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet clause reconciles before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetClauseByStatus(ByVal vesselName As String) As List(Of FleetClauseRepositoryRow)
            Dim result As New List(Of FleetClauseRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM dbo.FLEET_CLAUSE WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetClauseRepositoryRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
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
