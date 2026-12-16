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

    ''' <summary>Liability incident record as stored by the back office.</summary>
    Public Class LiabilityIncidentCalculatorRow
        Public Property IncidentNo As String
        Public Property LiabilityRef As String
        Public Property BrokerRef As String
        Public Property CargoClass As String
        Public Property TreatyRef As String
        Public Property SettlementDate As Date
        Public Property ExpiryDate As Date
        Public Property SumInsured As Decimal
        Public Property CreatedBy As String
        Public Property CurrencyCode As String
        Public Property Priority As Integer
        Public Property NetAmount As Decimal

    End Class

    ''' <summary>
    ''' Liability incident reports on after the broker amends the slip.
    ''' </summary>
    Public Class LiabilityIncidentCalculator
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
        ''' Liability incident reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateIncidentNo(ByVal rec As LiabilityIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.IncidentNo) Then
                problems.Add("Incident no is required")
            ElseIf rec.IncidentNo.Length > 12 Then
                problems.Add("Incident no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability incident loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 10 Then
                problems.Add("Liability ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability incident reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As LiabilityIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability incident validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As LiabilityIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability incident reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As LiabilityIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability incident recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As LiabilityIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2010, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability incident flags for sanction screening.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As LiabilityIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2005, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability incident reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As LiabilityIncidentCalculatorRow) As List(Of String)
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
        ''' Liability incident posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As LiabilityIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability incident flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As LiabilityIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability incident reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As LiabilityIncidentCalculatorRow) As List(Of String)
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
        ''' Liability incident allocates for the nightly close.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As LiabilityIncidentCalculatorRow) As List(Of String)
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
        ''' Liability incident screens so finance can reconcile.
        ''' </summary>
        Public Function FindLiabilityIncidentOpen(ByVal cargoClass As String) As List(Of LiabilityIncidentCalculatorRow)
            Dim result As New List(Of LiabilityIncidentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM dbo.LIABILITY_INCIDENT WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityIncidentCalculatorRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.TreatyRef = rdr.GetString(4)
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
