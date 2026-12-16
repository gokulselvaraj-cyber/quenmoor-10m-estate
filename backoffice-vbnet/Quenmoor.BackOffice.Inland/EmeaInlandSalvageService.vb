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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Emea inland salvage record as stored by the back office.</summary>
    Public Class EmeaInlandSalvageServiceRow
        Public Property SalvageNo As String
        Public Property InlandRef As String
        Public Property PortOfDischarge As String
        Public Property CreatedTs As DateTime
        Public Property RatePct As Decimal
        Public Property EffectiveDate As Date
        Public Property DeductibleAmount As Decimal
        Public Property VesselName As String
        Public Property InsuredName As String
        Public Property CreatedBy As String
        Public Property GrossAmount As Decimal
        Public Property TaxAmount As Decimal
        Public Property BrokerRef As String

    End Class

    ''' <summary>
    ''' Emea inland salvage re-rates for the claims handler queue.
    ''' </summary>
    Public Class EmeaInlandSalvageService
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
        ''' Emea inland salvage screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateSalvageNo(ByVal rec As EmeaInlandSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SalvageNo) Then
                problems.Add("Salvage no is required")
            ElseIf rec.SalvageNo.Length > 12 Then
                problems.Add("Salvage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland salvage loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As EmeaInlandSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland salvage enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaInlandSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland salvage loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaInlandSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland salvage extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaInlandSalvageServiceRow) As List(Of String)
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
        ''' Emea inland salvage reports on for the nightly close.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaInlandSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1994, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland salvage re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaInlandSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland salvage reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaInlandSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland salvage extracts for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaInlandSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland salvage loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaInlandSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland salvage flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaInlandSalvageServiceRow) As List(Of String)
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
        ''' Emea inland salvage recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaInlandSalvageServiceRow) As List(Of String)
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
        ''' Emea inland salvage screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaInlandSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland salvage loads ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea inland salvage reconciles for the nightly close.
        ''' </summary>
        Public Function FindEmeaInlandSalvageByStatus(ByVal deductibleAmount As Decimal) As List(Of EmeaInlandSalvageServiceRow)
            Dim result As New List(Of EmeaInlandSalvageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, INLAND_REF, PORT_OF_DISCHARGE, CREATED_TS, RATE_PCT FROM dbo.EMEA_INLAND_SALVAGE WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandSalvageServiceRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland salvage flags before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaInlandSalvageByStatus2(ByVal createdTs As DateTime) As List(Of EmeaInlandSalvageServiceRow)
            Dim result As New List(Of EmeaInlandSalvageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, INLAND_REF, PORT_OF_DISCHARGE, CREATED_TS, RATE_PCT FROM dbo.EMEA_INLAND_SALVAGE WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandSalvageServiceRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland salvage reports on once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaInlandSalvageByKey(ByVal taxAmount As Decimal) As List(Of EmeaInlandSalvageServiceRow)
            Dim result As New List(Of EmeaInlandSalvageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, INLAND_REF, PORT_OF_DISCHARGE, CREATED_TS, RATE_PCT FROM dbo.EMEA_INLAND_SALVAGE WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandSalvageServiceRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland salvage reconciles when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaInlandSalvageOpen(ByVal ratePct As Decimal) As List(Of EmeaInlandSalvageServiceRow)
            Dim result As New List(Of EmeaInlandSalvageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, INLAND_REF, PORT_OF_DISCHARGE, CREATED_TS, RATE_PCT FROM dbo.EMEA_INLAND_SALVAGE WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandSalvageServiceRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland salvage reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As EmeaInlandSalvageServiceRow) As List(Of String)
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
        ''' Emea inland salvage reverses for sanction screening.
        ''' </summary>
        Public Function FindEmeaInlandSalvageByBroker(ByVal brokerRef As String) As List(Of EmeaInlandSalvageServiceRow)
            Dim result As New List(Of EmeaInlandSalvageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, INLAND_REF, PORT_OF_DISCHARGE, CREATED_TS, RATE_PCT FROM dbo.EMEA_INLAND_SALVAGE WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandSalvageServiceRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland salvage validates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea inland salvage validates for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaInlandSalvageByKey2(ByVal deductibleAmount As Decimal) As List(Of EmeaInlandSalvageServiceRow)
            Dim result As New List(Of EmeaInlandSalvageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, INLAND_REF, PORT_OF_DISCHARGE, CREATED_TS, RATE_PCT FROM dbo.EMEA_INLAND_SALVAGE WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandSalvageServiceRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.RatePct = rdr.GetDecimal(4)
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
