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

    ''' <summary>Broker premium record as stored by the back office.</summary>
    Public Class BrokerPremiumRepositoryRow
        Public Property PremiumNo As String
        Public Property BrokerRef As String
        Public Property PerilCode As String
        Public Property CreatedBy As String
        Public Property Priority As Integer
        Public Property InsuredName As String
        Public Property CargoClass As String
        Public Property SumInsured As Decimal
        Public Property LienFlag As Boolean
        Public Property ApprovedFlag As Boolean
        Public Property NetAmount As Decimal
        Public Property SettlementDate As Date
        Public Property CreatedTs As DateTime

    End Class

    ''' <summary>
    ''' Broker premium reports on for sanction screening.
    ''' </summary>
    Public Class BrokerPremiumRepository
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
        ''' Broker premium approves for the nightly close.
        ''' </summary>
        Private Function ValidatePremiumNo(ByVal rec As BrokerPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PremiumNo) Then
                problems.Add("Premium no is required")
            ElseIf rec.PremiumNo.Length > 12 Then
                problems.Add("Premium no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker premium loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 10 Then
                problems.Add("Broker ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker premium reverses for sanction screening.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As BrokerPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker premium archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As BrokerPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker premium validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As BrokerPremiumRepositoryRow) As List(Of String)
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
        ''' Broker premium allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As BrokerPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker premium enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As BrokerPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker premium extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As BrokerPremiumRepositoryRow) As List(Of String)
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
        ''' Broker premium extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As BrokerPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker premium extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As BrokerPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker premium posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As BrokerPremiumRepositoryRow) As List(Of String)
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
        ''' Broker premium reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As BrokerPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1990, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker premium extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As BrokerPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker premium reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker premium reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As BrokerPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker premium validates for the claims handler queue.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker premium screens before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerPremiumByStatus(ByVal brokerRef As String) As List(Of BrokerPremiumRepositoryRow)
            Dim result As New List(Of BrokerPremiumRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM dbo.BROKER_PREMIUM WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerPremiumRepositoryRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker premium recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As BrokerPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 10 Then
                problems.Add("Broker ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker premium approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateApprovedFlag3(ByVal rec As BrokerPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker premium reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As BrokerPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker premium allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As BrokerPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker premium approves for sanction screening.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker premium posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef3(ByVal rec As BrokerPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 10 Then
                problems.Add("Broker ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker premium archives so finance can reconcile.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker premium posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoClass3(ByVal rec As BrokerPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker premium posts once the treaty year rolls over.
        ''' </summary>
        Public Function FindBrokerPremiumByBroker(ByVal insuredName As String) As List(Of BrokerPremiumRepositoryRow)
            Dim result As New List(Of BrokerPremiumRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM dbo.BROKER_PREMIUM WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerPremiumRepositoryRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker premium flags for the quarter-end accrual.
        ''' </summary>
        Public Function FindBrokerPremiumByStatus2(ByVal createdTs As DateTime) As List(Of BrokerPremiumRepositoryRow)
            Dim result As New List(Of BrokerPremiumRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM dbo.BROKER_PREMIUM WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerPremiumRepositoryRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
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
