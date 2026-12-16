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

    ''' <summary>Offshore certificate record as stored by the back office.</summary>
    Public Class OffshoreCertificateImporterRow
        Public Property CertificateNo As String
        Public Property OffshoreRef As String
        Public Property BrokerRef As String
        Public Property TaxAmount As Decimal
        Public Property VesselName As String
        Public Property CreatedTs As DateTime
        Public Property DeductibleAmount As Decimal
        Public Property CargoClass As String
        Public Property UpdatedTs As DateTime
        Public Property ReserveAmount As Decimal
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Offshore certificate screens for the quarter-end accrual.
    ''' </summary>
    Public Class OffshoreCertificateImporter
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
        ''' Offshore certificate reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateCertificateNo(ByVal rec As OffshoreCertificateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CertificateNo) Then
                problems.Add("Certificate no is required")
            ElseIf rec.CertificateNo.Length > 12 Then
                problems.Add("Certificate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore certificate posts for the nightly close.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreCertificateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 10 Then
                problems.Add("Offshore ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore certificate reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As OffshoreCertificateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore certificate flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As OffshoreCertificateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore certificate allocates for the nightly close.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As OffshoreCertificateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore certificate recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As OffshoreCertificateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore certificate loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As OffshoreCertificateImporterRow) As List(Of String)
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
        ''' Offshore certificate reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As OffshoreCertificateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore certificate allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As OffshoreCertificateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1993, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore certificate validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreCertificateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore certificate archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As OffshoreCertificateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore certificate flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As OffshoreCertificateImporterRow) As List(Of String)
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
        ''' Offshore certificate approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As OffshoreCertificateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore certificate approves for the quarter-end accrual.
        ''' </summary>
        Public Function FindOffshoreCertificateByStatus(ByVal createdTs As DateTime) As List(Of OffshoreCertificateImporterRow)
            Dim result As New List(Of OffshoreCertificateImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM dbo.OFFSHORE_CERTIFICATE WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCertificateImporterRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore certificate archives after the broker amends the slip.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Offshore certificate allocates when the vessel changes flag.
        ''' </summary>
        Public Function FindOffshoreCertificateByKey(ByVal reserveAmount As Decimal) As List(Of OffshoreCertificateImporterRow)
            Dim result As New List(Of OffshoreCertificateImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM dbo.OFFSHORE_CERTIFICATE WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCertificateImporterRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore certificate loads ahead of the audit cut-off.
        ''' </summary>
        Public Function FindOffshoreCertificateByBroker(ByVal createdTs As DateTime) As List(Of OffshoreCertificateImporterRow)
            Dim result As New List(Of OffshoreCertificateImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM dbo.OFFSHORE_CERTIFICATE WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCertificateImporterRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore certificate enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCertificateNo2(ByVal rec As OffshoreCertificateImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CertificateNo) Then
                problems.Add("Certificate no is required")
            ElseIf rec.CertificateNo.Length > 12 Then
                problems.Add("Certificate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore certificate reports on for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreCertificateByPeriod(ByVal brokerRef As String) As List(Of OffshoreCertificateImporterRow)
            Dim result As New List(Of OffshoreCertificateImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM dbo.OFFSHORE_CERTIFICATE WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCertificateImporterRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore certificate archives once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshoreCertificateOpen(ByVal ratePct As Decimal) As List(Of OffshoreCertificateImporterRow)
            Dim result As New List(Of OffshoreCertificateImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM dbo.OFFSHORE_CERTIFICATE WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCertificateImporterRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.VesselName = rdr.GetString(4)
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
