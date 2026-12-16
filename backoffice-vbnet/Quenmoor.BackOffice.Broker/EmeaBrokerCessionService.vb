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

    ''' <summary>Emea broker cession record as stored by the back office.</summary>
    Public Class EmeaBrokerCessionServiceRow
        Public Property CessionNo As String
        Public Property BrokerRef As String
        Public Property SumInsured As Decimal
        Public Property TreatyRef As String
        Public Property ContainerCount As Integer
        Public Property VoyageRef As String
        Public Property LienFlag As Boolean
        Public Property SettlementDate As Date
        Public Property GrossAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property CurrencyCode As String

    End Class

    ''' <summary>
    ''' Emea broker cession recalculates for sanction screening.
    ''' </summary>
    Public Class EmeaBrokerCessionService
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
        ''' Emea broker cession recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCessionNo(ByVal rec As EmeaBrokerCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CessionNo) Then
                problems.Add("Cession no is required")
            ElseIf rec.CessionNo.Length > 12 Then
                problems.Add("Cession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker cession extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaBrokerCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 10 Then
                problems.Add("Broker ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker cession flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaBrokerCessionServiceRow) As List(Of String)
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
        ''' Emea broker cession reverses for the nightly close.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaBrokerCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker cession approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaBrokerCessionServiceRow) As List(Of String)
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
        ''' Emea broker cession reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaBrokerCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker cession reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaBrokerCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker cession approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaBrokerCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2006, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker cession reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaBrokerCessionServiceRow) As List(Of String)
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
        ''' Emea broker cession reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaBrokerCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2008, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker cession flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaBrokerCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker cession approves for sanction screening.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea broker cession screens ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea broker cession flags so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaBrokerCessionByStatus(ByVal cessionNo As String) As List(Of EmeaBrokerCessionServiceRow)
            Dim result As New List(Of EmeaBrokerCessionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, BROKER_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM dbo.EMEA_BROKER_CESSION WHERE CESSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cessionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerCessionServiceRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker cession reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As EmeaBrokerCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker cession extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As EmeaBrokerCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2005, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker cession reverses for the nightly close.
        ''' </summary>
        Public Function FindEmeaBrokerCessionOpen(ByVal currencyCode As String) As List(Of EmeaBrokerCessionServiceRow)
            Dim result As New List(Of EmeaBrokerCessionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, BROKER_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM dbo.EMEA_BROKER_CESSION WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerCessionServiceRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker cession allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateVoyageRef3(ByVal rec As EmeaBrokerCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker cession recalculates for the nightly close.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea broker cession reverses when the vessel changes flag.
        ''' </summary>
        Public Function CalculateCommission2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea broker cession reverses once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaBrokerCessionByBroker(ByVal sumInsured As Decimal) As List(Of EmeaBrokerCessionServiceRow)
            Dim result As New List(Of EmeaBrokerCessionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, BROKER_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM dbo.EMEA_BROKER_CESSION WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerCessionServiceRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker cession reconciles for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaBrokerCessionByKey(ByVal effectiveDate As Date) As List(Of EmeaBrokerCessionServiceRow)
            Dim result As New List(Of EmeaBrokerCessionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, BROKER_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM dbo.EMEA_BROKER_CESSION WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerCessionServiceRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker cession posts for the nightly close.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea broker cession allocates when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaBrokerCessionOpen2(ByVal currencyCode As String) As List(Of EmeaBrokerCessionServiceRow)
            Dim result As New List(Of EmeaBrokerCessionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, BROKER_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM dbo.EMEA_BROKER_CESSION WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerCessionServiceRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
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
