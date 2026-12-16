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

    ''' <summary>Liability cession record as stored by the back office.</summary>
    Public Class LiabilityCessionImporterRow
        Public Property CessionNo As String
        Public Property LiabilityRef As String
        Public Property Priority As Integer
        Public Property BrokerRef As String
        Public Property ContactEmail As String
        Public Property SumInsured As Decimal
        Public Property CurrencyCode As String
        Public Property NetAmount As Decimal
        Public Property PortOfDischarge As String

    End Class

    ''' <summary>
    ''' Liability cession enriches for the quarter-end accrual.
    ''' </summary>
    Public Class LiabilityCessionImporter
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
        ''' Liability cession validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCessionNo(ByVal rec As LiabilityCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CessionNo) Then
                problems.Add("Cession no is required")
            ElseIf rec.CessionNo.Length > 12 Then
                problems.Add("Cession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability cession posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability cession flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As LiabilityCessionImporterRow) As List(Of String)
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
        ''' Liability cession extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As LiabilityCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability cession recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As LiabilityCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability cession allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As LiabilityCessionImporterRow) As List(Of String)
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
        ''' Liability cession reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As LiabilityCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability cession loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As LiabilityCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 5000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability cession recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As LiabilityCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability cession allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCessionNo2(ByVal rec As LiabilityCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CessionNo) Then
                problems.Add("Cession no is required")
            ElseIf rec.CessionNo.Length > 12 Then
                problems.Add("Cession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability cession validates when the vessel changes flag.
        ''' </summary>
        Public Function FindLiabilityCessionByKey(ByVal netAmount As Decimal) As List(Of LiabilityCessionImporterRow)
            Dim result As New List(Of LiabilityCessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM dbo.LIABILITY_CESSION WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityCessionImporterRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability cession recalculates when the surveyor report arrives.
        ''' </summary>
        Public Function FindLiabilityCessionByPeriod(ByVal currencyCode As String) As List(Of LiabilityCessionImporterRow)
            Dim result As New List(Of LiabilityCessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM dbo.LIABILITY_CESSION WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityCessionImporterRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability cession screens for the nightly close.
        ''' </summary>
        Private Function ValidateCessionNo3(ByVal rec As LiabilityCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CessionNo) Then
                problems.Add("Cession no is required")
            ElseIf rec.CessionNo.Length > 12 Then
                problems.Add("Cession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability cession reports on before it reaches the ledger.
        ''' </summary>
        Public Function FindLiabilityCessionOpen(ByVal liabilityRef As String) As List(Of LiabilityCessionImporterRow)
            Dim result As New List(Of LiabilityCessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM dbo.LIABILITY_CESSION WHERE LIABILITY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", liabilityRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityCessionImporterRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability cession allocates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
