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

    ''' <summary>Emea offshore audit record as stored by the back office.</summary>
    Public Class EmeaOffshoreAuditServiceRow
        Public Property AuditNo As String
        Public Property OffshoreRef As String
        Public Property SumInsured As Decimal
        Public Property RatePct As Decimal
        Public Property BrokerRef As String
        Public Property SettlementDate As Date
        Public Property LienFlag As Boolean
        Public Property ReserveAmount As Decimal
        Public Property Remarks As String
        Public Property UpdatedTs As DateTime
        Public Property CurrencyCode As String
        Public Property Quantity As Integer
        Public Property VoyageRef As String

    End Class

    ''' <summary>
    ''' Emea offshore audit flags when the vessel changes flag.
    ''' </summary>
    Public Class EmeaOffshoreAuditService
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
        ''' Emea offshore audit flags for sanction screening.
        ''' </summary>
        Private Function ValidateAuditNo(ByVal rec As EmeaOffshoreAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AuditNo) Then
                problems.Add("Audit no is required")
            ElseIf rec.AuditNo.Length > 12 Then
                problems.Add("Audit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore audit reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As EmeaOffshoreAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore audit flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaOffshoreAuditServiceRow) As List(Of String)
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
        ''' Emea offshore audit extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaOffshoreAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore audit re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaOffshoreAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore audit loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaOffshoreAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2008, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore audit reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaOffshoreAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore audit reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaOffshoreAuditServiceRow) As List(Of String)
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
        ''' Emea offshore audit posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaOffshoreAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore audit re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaOffshoreAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore audit re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaOffshoreAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore audit re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaOffshoreAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore audit approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaOffshoreAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore audit loads for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaOffshoreAuditByBroker(ByVal lienFlag As Boolean) As List(Of EmeaOffshoreAuditServiceRow)
            Dim result As New List(Of EmeaOffshoreAuditServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, OFFSHORE_REF, SUM_INSURED, RATE_PCT, BROKER_REF FROM dbo.EMEA_OFFSHORE_AUDIT WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreAuditServiceRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore audit reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As EmeaOffshoreAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore audit extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As EmeaOffshoreAuditServiceRow) As List(Of String)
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
        ''' Emea offshore audit validates for sanction screening.
        ''' </summary>
        Public Function FindEmeaOffshoreAuditOpen(ByVal settlementDate As Date) As List(Of EmeaOffshoreAuditServiceRow)
            Dim result As New List(Of EmeaOffshoreAuditServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, OFFSHORE_REF, SUM_INSURED, RATE_PCT, BROKER_REF FROM dbo.EMEA_OFFSHORE_AUDIT WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreAuditServiceRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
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
