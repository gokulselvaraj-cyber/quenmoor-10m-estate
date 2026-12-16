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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Inland commission record as stored by the back office.</summary>
    Public Class InlandCommissionServiceRow
        Public Property CommissionNo As String
        Public Property InlandRef As String
        Public Property VoyageRef As String
        Public Property ExpiryDate As Date
        Public Property Remarks As String
        Public Property LienFlag As Boolean
        Public Property SettlementDate As Date
        Public Property DeductibleAmount As Decimal
        Public Property ContainerCount As Integer
        Public Property Priority As Integer
        Public Property PortOfLoading As String
        Public Property ReserveAmount As Decimal
        Public Property VesselName As String
        Public Property TaxAmount As Decimal

    End Class

    ''' <summary>
    ''' Inland commission enriches when the surveyor report arrives.
    ''' </summary>
    Public Class InlandCommissionService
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
        ''' Inland commission archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateCommissionNo(ByVal rec As InlandCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CommissionNo) Then
                problems.Add("Commission no is required")
            ElseIf rec.CommissionNo.Length > 12 Then
                problems.Add("Commission no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland commission screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 16 Then
                problems.Add("Inland ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland commission loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As InlandCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland commission reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As InlandCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1996, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland commission flags for the nightly close.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As InlandCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland commission loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As InlandCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland commission reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As InlandCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1996, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland commission reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As InlandCommissionServiceRow) As List(Of String)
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
        ''' Inland commission enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As InlandCommissionServiceRow) As List(Of String)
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
        ''' Inland commission approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As InlandCommissionServiceRow) As List(Of String)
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
        ''' Inland commission archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As InlandCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland commission re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As InlandCommissionServiceRow) As List(Of String)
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
        ''' Inland commission reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As InlandCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland commission validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As InlandCommissionServiceRow) As List(Of String)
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
        ''' Inland commission reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As InlandCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland commission posts for the nightly close.
        ''' </summary>
        Public Function FindInlandCommissionOpen(ByVal inlandRef As String) As List(Of InlandCommissionServiceRow)
            Dim result As New List(Of InlandCommissionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM dbo.INLAND_COMMISSION WHERE INLAND_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inlandRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandCommissionServiceRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland commission archives once the treaty year rolls over.
        ''' </summary>
        Public Function FindInlandCommissionByPeriod(ByVal inlandRef As String) As List(Of InlandCommissionServiceRow)
            Dim result As New List(Of InlandCommissionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM dbo.INLAND_COMMISSION WHERE INLAND_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inlandRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandCommissionServiceRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland commission screens for the monthly bordereau.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
