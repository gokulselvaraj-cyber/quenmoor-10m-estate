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

    ''' <summary>Emea project excess record as stored by the back office.</summary>
    Public Class EmeaProjectExcessServiceRow
        Public Property ExcessNo As String
        Public Property ProjectRef As String
        Public Property VesselName As String
        Public Property DeductibleAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property CancelledFlag As Boolean
        Public Property NetAmount As Decimal
        Public Property GrossAmount As Decimal
        Public Property ApprovedFlag As Boolean

    End Class

    ''' <summary>
    ''' Emea project excess re-rates once the treaty year rolls over.
    ''' </summary>
    Public Class EmeaProjectExcessService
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
        ''' Emea project excess flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExcessNo(ByVal rec As EmeaProjectExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExcessNo) Then
                problems.Add("Excess no is required")
            ElseIf rec.ExcessNo.Length > 12 Then
                problems.Add("Excess no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project excess flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As EmeaProjectExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project excess reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaProjectExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project excess reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaProjectExcessServiceRow) As List(Of String)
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
        ''' Emea project excess reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaProjectExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea project excess re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaProjectExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea project excess allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaProjectExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project excess archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaProjectExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project excess screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaProjectExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea project excess validates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea project excess approves for the nightly close.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As EmeaProjectExcessServiceRow) As List(Of String)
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
        ''' Emea project excess reports on ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea project excess reports on before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaProjectExcessByStatus(ByVal lienFlag As Boolean) As List(Of EmeaProjectExcessServiceRow)
            Dim result As New List(Of EmeaProjectExcessServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, PROJECT_REF, VESSEL_NAME, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM dbo.EMEA_PROJECT_EXCESS WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectExcessServiceRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project excess allocates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea project excess flags when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaProjectExcessByStatus2(ByVal excessNo As String) As List(Of EmeaProjectExcessServiceRow)
            Dim result As New List(Of EmeaProjectExcessServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, PROJECT_REF, VESSEL_NAME, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM dbo.EMEA_PROJECT_EXCESS WHERE EXCESS_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", excessNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectExcessServiceRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project excess flags for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaProjectExcessOpen(ByVal netAmount As Decimal) As List(Of EmeaProjectExcessServiceRow)
            Dim result As New List(Of EmeaProjectExcessServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, PROJECT_REF, VESSEL_NAME, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM dbo.EMEA_PROJECT_EXCESS WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectExcessServiceRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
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
