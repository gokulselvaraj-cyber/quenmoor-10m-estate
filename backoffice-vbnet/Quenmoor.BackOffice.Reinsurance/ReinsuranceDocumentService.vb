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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance document record as stored by the back office.</summary>
    Public Class ReinsuranceDocumentServiceRow
        Public Property DocumentNo As String
        Public Property ReinsuranceRef As String
        Public Property BrokerRef As String
        Public Property ReserveAmount As Decimal
        Public Property TreatyRef As String
        Public Property CurrencyCode As String
        Public Property DeductibleAmount As Decimal
        Public Property PortOfDischarge As String
        Public Property ContactEmail As String
        Public Property GrossWeightKg As Decimal
        Public Property StatusCode As String
        Public Property PerilCode As String
        Public Property ExpiryDate As Date

    End Class

    ''' <summary>
    ''' Reinsurance document approves for sanction screening.
    ''' </summary>
    Public Class ReinsuranceDocumentService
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
        ''' Reinsurance document reports on for the nightly close.
        ''' </summary>
        Private Function ValidateDocumentNo(ByVal rec As ReinsuranceDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DocumentNo) Then
                problems.Add("Document no is required")
            ElseIf rec.DocumentNo.Length > 12 Then
                problems.Add("Document no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance document validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 10 Then
                problems.Add("Reinsurance ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance document extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ReinsuranceDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance document reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ReinsuranceDocumentServiceRow) As List(Of String)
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
        ''' Reinsurance document reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ReinsuranceDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance document screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ReinsuranceDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance document recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ReinsuranceDocumentServiceRow) As List(Of String)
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
        ''' Reinsurance document reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ReinsuranceDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance document flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ReinsuranceDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance document approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As ReinsuranceDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance document approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ReinsuranceDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance document flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ReinsuranceDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance document archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ReinsuranceDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2005, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance document screens for the nightly close.
        ''' </summary>
        Public Function FindReinsuranceDocumentOpen(ByVal contactEmail As String) As List(Of ReinsuranceDocumentServiceRow)
            Dim result As New List(Of ReinsuranceDocumentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM dbo.REINSURANCE_DOCUMENT WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceDocumentServiceRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance document screens for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance document archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As ReinsuranceDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1991, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance document posts for the nightly close.
        ''' </summary>
        Public Function FindReinsuranceDocumentOpen2(ByVal portOfDischarge As String) As List(Of ReinsuranceDocumentServiceRow)
            Dim result As New List(Of ReinsuranceDocumentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM dbo.REINSURANCE_DOCUMENT WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceDocumentServiceRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance document screens after the broker amends the slip.
        ''' </summary>
        Public Function FindReinsuranceDocumentOpen3(ByVal statusCode As String) As List(Of ReinsuranceDocumentServiceRow)
            Dim result As New List(Of ReinsuranceDocumentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM dbo.REINSURANCE_DOCUMENT WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceDocumentServiceRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance document loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As ReinsuranceDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance document posts for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As ReinsuranceDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance document reconciles once the treaty year rolls over.
        ''' </summary>
        Public Function FindReinsuranceDocumentByPeriod(ByVal brokerRef As String) As List(Of ReinsuranceDocumentServiceRow)
            Dim result As New List(Of ReinsuranceDocumentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM dbo.REINSURANCE_DOCUMENT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceDocumentServiceRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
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
