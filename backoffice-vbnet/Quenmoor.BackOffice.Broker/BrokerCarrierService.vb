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

    ''' <summary>Broker carrier record as stored by the back office.</summary>
    Public Class BrokerCarrierServiceRow
        Public Property CarrierNo As String
        Public Property BrokerRef As String
        Public Property ContactEmail As String
        Public Property EffectiveDate As Date
        Public Property DeductibleAmount As Decimal
        Public Property PortOfLoading As String
        Public Property CancelledFlag As Boolean
        Public Property CreatedBy As String
        Public Property CreatedTs As DateTime
        Public Property VesselName As String
        Public Property UpdatedTs As DateTime
        Public Property ApprovedFlag As Boolean

    End Class

    ''' <summary>
    ''' Broker carrier screens for the quarter-end accrual.
    ''' </summary>
    Public Class BrokerCarrierService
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
        ''' Broker carrier reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCarrierNo(ByVal rec As BrokerCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CarrierNo) Then
                problems.Add("Carrier no is required")
            ElseIf rec.CarrierNo.Length > 12 Then
                problems.Add("Carrier no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker carrier reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker carrier archives for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As BrokerCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker carrier validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As BrokerCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2009, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker carrier reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As BrokerCarrierServiceRow) As List(Of String)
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
        ''' Broker carrier validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As BrokerCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker carrier reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As BrokerCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker carrier reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As BrokerCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker carrier validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As BrokerCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker carrier validates for sanction screening.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As BrokerCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker carrier flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As BrokerCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker carrier allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As BrokerCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker carrier screens when the vessel changes flag.
        ''' </summary>
        Public Function FindBrokerCarrierByPeriod(ByVal portOfLoading As String) As List(Of BrokerCarrierServiceRow)
            Dim result As New List(Of BrokerCarrierServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM dbo.BROKER_CARRIER WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCarrierServiceRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker carrier reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As BrokerCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker carrier flags ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Broker carrier enriches for the nightly close.
        ''' </summary>
        Public Function FindBrokerCarrierByPeriod2(ByVal contactEmail As String) As List(Of BrokerCarrierServiceRow)
            Dim result As New List(Of BrokerCarrierServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM dbo.BROKER_CARRIER WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCarrierServiceRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker carrier extracts for the claims handler queue.
        ''' </summary>
        Public Function FindBrokerCarrierByPeriod3(ByVal effectiveDate As Date) As List(Of BrokerCarrierServiceRow)
            Dim result As New List(Of BrokerCarrierServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM dbo.BROKER_CARRIER WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCarrierServiceRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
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
