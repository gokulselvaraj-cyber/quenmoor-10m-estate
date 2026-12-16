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

Namespace Quenmoor.BackOffice.Storage

    ''' <summary>Storage payment record as stored by the back office.</summary>
    Public Class StoragePaymentProcessorRow
        Public Property PaymentNo As String
        Public Property StorageRef As String
        Public Property VoyageRef As String
        Public Property CreatedTs As DateTime
        Public Property InsuredName As String
        Public Property NetAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property CurrencyCode As String
        Public Property BrokerRef As String
        Public Property ExpiryDate As Date
        Public Property RatePct As Decimal
        Public Property CargoClass As String
        Public Property ContactEmail As String
        Public Property LienFlag As Boolean

    End Class

    ''' <summary>
    ''' Storage payment re-rates so finance can reconcile.
    ''' </summary>
    Public Class StoragePaymentProcessor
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
        ''' Storage payment enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePaymentNo(ByVal rec As StoragePaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PaymentNo) Then
                problems.Add("Payment no is required")
            ElseIf rec.PaymentNo.Length > 12 Then
                problems.Add("Payment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage payment reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StoragePaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage payment re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As StoragePaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage payment flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As StoragePaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1991, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage payment archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As StoragePaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage payment allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As StoragePaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage payment recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As StoragePaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1998, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage payment validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As StoragePaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage payment recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As StoragePaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage payment flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As StoragePaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1994, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage payment re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As StoragePaymentProcessorRow) As List(Of String)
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
        ''' Storage payment screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As StoragePaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage payment screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As StoragePaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage payment archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As StoragePaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage payment screens for sanction screening.
        ''' </summary>
        Public Function FindStoragePaymentOpen(ByVal voyageRef As String) As List(Of StoragePaymentProcessorRow)
            Dim result As New List(Of StoragePaymentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM dbo.STORAGE_PAYMENT WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StoragePaymentProcessorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage payment reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As StoragePaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2000, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage payment validates for the quarter-end accrual.
        ''' </summary>
        Public Function FindStoragePaymentOpen2(ByVal insuredName As String) As List(Of StoragePaymentProcessorRow)
            Dim result As New List(Of StoragePaymentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM dbo.STORAGE_PAYMENT WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StoragePaymentProcessorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage payment screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As StoragePaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage payment posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateExpiryDate3(ByVal rec As StoragePaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2008, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage payment recalculates for sanction screening.
        ''' </summary>
        Public Function FindStoragePaymentByKey(ByVal brokerRef As String) As List(Of StoragePaymentProcessorRow)
            Dim result As New List(Of StoragePaymentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM dbo.STORAGE_PAYMENT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StoragePaymentProcessorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage payment validates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Storage payment reconciles once the treaty year rolls over.
        ''' </summary>
        Public Function FindStoragePaymentByBroker(ByVal contactEmail As String) As List(Of StoragePaymentProcessorRow)
            Dim result As New List(Of StoragePaymentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM dbo.STORAGE_PAYMENT WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StoragePaymentProcessorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage payment reverses for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage payment posts for the nightly close.
        ''' </summary>
        Public Function FindStoragePaymentByKey2(ByVal ratePct As Decimal) As List(Of StoragePaymentProcessorRow)
            Dim result As New List(Of StoragePaymentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM dbo.STORAGE_PAYMENT WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StoragePaymentProcessorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.InsuredName = rdr.GetString(4)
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
