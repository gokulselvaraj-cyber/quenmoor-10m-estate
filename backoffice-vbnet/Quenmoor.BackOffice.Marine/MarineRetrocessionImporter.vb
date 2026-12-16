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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Marine retrocession record as stored by the back office.</summary>
    Public Class MarineRetrocessionImporterRow
        Public Property RetrocessionNo As String
        Public Property MarineRef As String
        Public Property TreatyRef As String
        Public Property InsuredName As String
        Public Property LienFlag As Boolean
        Public Property SettlementDate As Date
        Public Property CountryCode As String
        Public Property BrokerRef As String
        Public Property NetAmount As Decimal
        Public Property Remarks As String
        Public Property CreatedBy As String

    End Class

    ''' <summary>
    ''' Marine retrocession allocates for the monthly bordereau.
    ''' </summary>
    Public Class MarineRetrocessionImporter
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
        ''' Marine retrocession posts for sanction screening.
        ''' </summary>
        Private Function ValidateRetrocessionNo(ByVal rec As MarineRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RetrocessionNo) Then
                problems.Add("Retrocession no is required")
            ElseIf rec.RetrocessionNo.Length > 12 Then
                problems.Add("Retrocession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine retrocession loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 12 Then
                problems.Add("Marine ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine retrocession screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As MarineRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine retrocession enriches for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As MarineRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine retrocession screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As MarineRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine retrocession approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As MarineRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2000, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine retrocession reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As MarineRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine retrocession loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As MarineRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine retrocession reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As MarineRetrocessionImporterRow) As List(Of String)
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
        ''' Marine retrocession approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As MarineRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine retrocession enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As MarineRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine retrocession approves for sanction screening.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As MarineRetrocessionImporterRow) As List(Of String)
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
        ''' Marine retrocession enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As MarineRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine retrocession approves ahead of the audit cut-off.
        ''' </summary>
        Public Function FindMarineRetrocessionByBroker(ByVal settlementDate As Date) As List(Of MarineRetrocessionImporterRow)
            Dim result As New List(Of MarineRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM dbo.MARINE_RETROCESSION WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine retrocession enriches after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Marine retrocession recalculates so finance can reconcile.
        ''' </summary>
        Public Function FindMarineRetrocessionByKey(ByVal treatyRef As String) As List(Of MarineRetrocessionImporterRow)
            Dim result As New List(Of MarineRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM dbo.MARINE_RETROCESSION WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine retrocession recalculates when the surveyor report arrives.
        ''' </summary>
        Public Function FindMarineRetrocessionByPeriod(ByVal netAmount As Decimal) As List(Of MarineRetrocessionImporterRow)
            Dim result As New List(Of MarineRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM dbo.MARINE_RETROCESSION WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine retrocession loads for the monthly bordereau.
        ''' </summary>
        Public Function FindMarineRetrocessionByKey2(ByVal netAmount As Decimal) As List(Of MarineRetrocessionImporterRow)
            Dim result As New List(Of MarineRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM dbo.MARINE_RETROCESSION WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine retrocession reports on after the broker amends the slip.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine retrocession recalculates so finance can reconcile.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine retrocession allocates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Marine retrocession recalculates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindMarineRetrocessionByKey3(ByVal brokerRef As String) As List(Of MarineRetrocessionImporterRow)
            Dim result As New List(Of MarineRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM dbo.MARINE_RETROCESSION WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine retrocession approves when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine retrocession allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateMarineRef2(ByVal rec As MarineRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 12 Then
                problems.Add("Marine ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine retrocession extracts when the vessel changes flag.
        ''' </summary>
        Public Function FindMarineRetrocessionByKey4(ByVal createdBy As String) As List(Of MarineRetrocessionImporterRow)
            Dim result As New List(Of MarineRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM dbo.MARINE_RETROCESSION WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine retrocession validates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateCommission2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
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
