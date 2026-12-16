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

    ''' <summary>Broker exclusion record as stored by the back office.</summary>
    Public Class BrokerExclusionServiceRow
        Public Property ExclusionNo As String
        Public Property BrokerRef As String
        Public Property ContactEmail As String
        Public Property CurrencyCode As String
        Public Property UpdatedTs As DateTime
        Public Property PerilCode As String
        Public Property PortOfLoading As String
        Public Property GrossAmount As Decimal
        Public Property Remarks As String
        Public Property TreatyRef As String

    End Class

    ''' <summary>
    ''' Broker exclusion recalculates for the nightly close.
    ''' </summary>
    Public Class BrokerExclusionService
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
        ''' Broker exclusion flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExclusionNo(ByVal rec As BrokerExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exclusion recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exclusion validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As BrokerExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exclusion loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As BrokerExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exclusion posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As BrokerExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2004, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exclusion archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As BrokerExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exclusion posts for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As BrokerExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exclusion approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As BrokerExclusionServiceRow) As List(Of String)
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
        ''' Broker exclusion approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As BrokerExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exclusion reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As BrokerExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exclusion reverses after the broker amends the slip.
        ''' </summary>
        Public Function FindBrokerExclusionByStatus(ByVal treatyRef As String) As List(Of BrokerExclusionServiceRow)
            Dim result As New List(Of BrokerExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, BROKER_REF, CONTACT_EMAIL, CURRENCY_CODE, UPDATED_TS FROM dbo.BROKER_EXCLUSION WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker exclusion allocates when the surveyor report arrives.
        ''' </summary>
        Public Function FindBrokerExclusionByStatus2(ByVal grossAmount As Decimal) As List(Of BrokerExclusionServiceRow)
            Dim result As New List(Of BrokerExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, BROKER_REF, CONTACT_EMAIL, CURRENCY_CODE, UPDATED_TS FROM dbo.BROKER_EXCLUSION WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker exclusion posts for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As BrokerExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exclusion reconciles when the vessel changes flag.
        ''' </summary>
        Public Function FindBrokerExclusionByPeriod(ByVal brokerRef As String) As List(Of BrokerExclusionServiceRow)
            Dim result As New List(Of BrokerExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, BROKER_REF, CONTACT_EMAIL, CURRENCY_CODE, UPDATED_TS FROM dbo.BROKER_EXCLUSION WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker exclusion archives for sanction screening.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Broker exclusion reverses when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Broker exclusion recalculates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLevy3(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Broker exclusion reverses for sanction screening.
        ''' </summary>
        Public Function FindBrokerExclusionByBroker(ByVal updatedTs As DateTime) As List(Of BrokerExclusionServiceRow)
            Dim result As New List(Of BrokerExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, BROKER_REF, CONTACT_EMAIL, CURRENCY_CODE, UPDATED_TS FROM dbo.BROKER_EXCLUSION WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker exclusion re-rates for sanction screening.
        ''' </summary>
        Public Function FindBrokerExclusionByKey(ByVal currencyCode As String) As List(Of BrokerExclusionServiceRow)
            Dim result As New List(Of BrokerExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, BROKER_REF, CONTACT_EMAIL, CURRENCY_CODE, UPDATED_TS FROM dbo.BROKER_EXCLUSION WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker exclusion re-rates for the claims handler queue.
        ''' </summary>
        Public Function FindBrokerExclusionByKey2(ByVal currencyCode As String) As List(Of BrokerExclusionServiceRow)
            Dim result As New List(Of BrokerExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, BROKER_REF, CONTACT_EMAIL, CURRENCY_CODE, UPDATED_TS FROM dbo.BROKER_EXCLUSION WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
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
