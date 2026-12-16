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

    ''' <summary>Broker treaty record as stored by the back office.</summary>
    Public Class BrokerTreatyRepositoryRow
        Public Property TreatyNo As String
        Public Property BrokerRef As String
        Public Property CreatedBy As String
        Public Property SurveyorRef As String
        Public Property CreatedTs As DateTime
        Public Property LineCount As Integer
        Public Property Priority As Integer
        Public Property LienFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property CurrencyCode As String
        Public Property VesselName As String
        Public Property Quantity As Integer
        Public Property CancelledFlag As Boolean
        Public Property SumInsured As Decimal

    End Class

    ''' <summary>
    ''' Broker treaty extracts before it reaches the ledger.
    ''' </summary>
    Public Class BrokerTreatyRepository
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
        ''' Broker treaty reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyNo(ByVal rec As BrokerTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyNo) Then
                problems.Add("Treaty no is required")
            ElseIf rec.TreatyNo.Length > 12 Then
                problems.Add("Treaty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker treaty reports on for sanction screening.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker treaty re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As BrokerTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker treaty enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As BrokerTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker treaty loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As BrokerTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1997, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker treaty flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As BrokerTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker treaty posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As BrokerTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker treaty enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As BrokerTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker treaty re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As BrokerTreatyRepositoryRow) As List(Of String)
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
        ''' Broker treaty flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As BrokerTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker treaty reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As BrokerTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker treaty reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As BrokerTreatyRepositoryRow) As List(Of String)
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
        ''' Broker treaty posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As BrokerTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker treaty posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As BrokerTreatyRepositoryRow) As List(Of String)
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
        ''' Broker treaty reports on ahead of the audit cut-off.
        ''' </summary>
        Public Function FindBrokerTreatyByStatus(ByVal createdTs As DateTime) As List(Of BrokerTreatyRepositoryRow)
            Dim result As New List(Of BrokerTreatyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, BROKER_REF, CREATED_BY, SURVEYOR_REF, CREATED_TS FROM dbo.BROKER_TREATY WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerTreatyRepositoryRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker treaty reverses for the nightly close.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As BrokerTreatyRepositoryRow) As List(Of String)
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
        ''' Broker treaty re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As BrokerTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker treaty flags for the claims handler queue.
        ''' </summary>
        Public Function FindBrokerTreatyByKey(ByVal quantity As Integer) As List(Of BrokerTreatyRepositoryRow)
            Dim result As New List(Of BrokerTreatyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, BROKER_REF, CREATED_BY, SURVEYOR_REF, CREATED_TS FROM dbo.BROKER_TREATY WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerTreatyRepositoryRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker treaty archives for the nightly close.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker treaty flags so finance can reconcile.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker treaty loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindBrokerTreatyByStatus2(ByVal sumInsured As Decimal) As List(Of BrokerTreatyRepositoryRow)
            Dim result As New List(Of BrokerTreatyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, BROKER_REF, CREATED_BY, SURVEYOR_REF, CREATED_TS FROM dbo.BROKER_TREATY WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerTreatyRepositoryRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker treaty validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As BrokerTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker treaty re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As BrokerTreatyRepositoryRow) As List(Of String)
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
        ''' Broker treaty reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedTs3(ByVal rec As BrokerTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker treaty validates for the quarter-end accrual.
        ''' </summary>
        Public Function FindBrokerTreatyByKey2(ByVal lienFlag As Boolean) As List(Of BrokerTreatyRepositoryRow)
            Dim result As New List(Of BrokerTreatyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, BROKER_REF, CREATED_BY, SURVEYOR_REF, CREATED_TS FROM dbo.BROKER_TREATY WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerTreatyRepositoryRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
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
