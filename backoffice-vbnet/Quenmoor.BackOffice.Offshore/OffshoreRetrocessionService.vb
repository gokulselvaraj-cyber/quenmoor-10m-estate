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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Offshore retrocession record as stored by the back office.</summary>
    Public Class OffshoreRetrocessionServiceRow
        Public Property RetrocessionNo As String
        Public Property OffshoreRef As String
        Public Property LienFlag As Boolean
        Public Property ApprovedFlag As Boolean
        Public Property Quantity As Integer
        Public Property Priority As Integer
        Public Property StatusCode As String
        Public Property SettlementDate As Date
        Public Property BrokerRef As String
        Public Property DeductibleAmount As Decimal
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Offshore retrocession allocates when the vessel changes flag.
    ''' </summary>
    Public Class OffshoreRetrocessionService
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
        ''' Offshore retrocession reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateRetrocessionNo(ByVal rec As OffshoreRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RetrocessionNo) Then
                problems.Add("Retrocession no is required")
            ElseIf rec.RetrocessionNo.Length > 12 Then
                problems.Add("Retrocession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore retrocession archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore retrocession posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As OffshoreRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore retrocession extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshoreRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore retrocession reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As OffshoreRetrocessionServiceRow) As List(Of String)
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
        ''' Offshore retrocession archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As OffshoreRetrocessionServiceRow) As List(Of String)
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
        ''' Offshore retrocession extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As OffshoreRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore retrocession validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As OffshoreRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2009, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore retrocession validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As OffshoreRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore retrocession archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As OffshoreRetrocessionServiceRow) As List(Of String)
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
        ''' Offshore retrocession reverses for sanction screening.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As OffshoreRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore retrocession posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As OffshoreRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore retrocession extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As OffshoreRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore retrocession allocates for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreRetrocessionByKey(ByVal lienFlag As Boolean) As List(Of OffshoreRetrocessionServiceRow)
            Dim result As New List(Of OffshoreRetrocessionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, OFFSHORE_REF, LIEN_FLAG, APPROVED_FLAG, QUANTITY FROM dbo.OFFSHORE_RETROCESSION WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreRetrocessionServiceRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore retrocession reports on so finance can reconcile.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore retrocession extracts when the vessel changes flag.
        ''' </summary>
        Public Function FindOffshoreRetrocessionByBroker(ByVal settlementDate As Date) As List(Of OffshoreRetrocessionServiceRow)
            Dim result As New List(Of OffshoreRetrocessionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, OFFSHORE_REF, LIEN_FLAG, APPROVED_FLAG, QUANTITY FROM dbo.OFFSHORE_RETROCESSION WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreRetrocessionServiceRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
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
