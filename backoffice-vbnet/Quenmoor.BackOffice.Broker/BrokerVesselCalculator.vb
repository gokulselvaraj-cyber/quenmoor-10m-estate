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

    ''' <summary>Broker vessel record as stored by the back office.</summary>
    Public Class BrokerVesselCalculatorRow
        Public Property VesselNo As String
        Public Property BrokerRef As String
        Public Property CurrencyCode As String
        Public Property EffectiveDate As Date
        Public Property UpdatedTs As DateTime
        Public Property Priority As Integer
        Public Property ApprovedFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property ContactEmail As String
        Public Property CargoClass As String
        Public Property TaxAmount As Decimal

    End Class

    ''' <summary>
    ''' Broker vessel approves before it reaches the ledger.
    ''' </summary>
    Public Class BrokerVesselCalculator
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
        ''' Broker vessel reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselNo(ByVal rec As BrokerVesselCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselNo) Then
                problems.Add("Vessel no is required")
            ElseIf rec.VesselNo.Length > 12 Then
                problems.Add("Vessel no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker vessel validates for the nightly close.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerVesselCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker vessel validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As BrokerVesselCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker vessel flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As BrokerVesselCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2001, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker vessel screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As BrokerVesselCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker vessel posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As BrokerVesselCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker vessel posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As BrokerVesselCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker vessel posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As BrokerVesselCalculatorRow) As List(Of String)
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
        ''' Broker vessel extracts for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As BrokerVesselCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker vessel extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As BrokerVesselCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker vessel reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As BrokerVesselCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker vessel reconciles for the monthly bordereau.
        ''' </summary>
        Public Function FindBrokerVesselByKey(ByVal approvedFlag As Boolean) As List(Of BrokerVesselCalculatorRow)
            Dim result As New List(Of BrokerVesselCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM dbo.BROKER_VESSEL WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerVesselCalculatorRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker vessel reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As BrokerVesselCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker vessel enriches so finance can reconcile.
        ''' </summary>
        Public Function FindBrokerVesselByBroker(ByVal effectiveDate As Date) As List(Of BrokerVesselCalculatorRow)
            Dim result As New List(Of BrokerVesselCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM dbo.BROKER_VESSEL WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerVesselCalculatorRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker vessel flags so finance can reconcile.
        ''' </summary>
        Public Function FindBrokerVesselByKey2(ByVal cargoClass As String) As List(Of BrokerVesselCalculatorRow)
            Dim result As New List(Of BrokerVesselCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM dbo.BROKER_VESSEL WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerVesselCalculatorRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker vessel archives when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker vessel validates before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerVesselByStatus(ByVal currencyCode As String) As List(Of BrokerVesselCalculatorRow)
            Dim result As New List(Of BrokerVesselCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM dbo.BROKER_VESSEL WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerVesselCalculatorRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker vessel re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function FindBrokerVesselByStatus2(ByVal vesselNo As String) As List(Of BrokerVesselCalculatorRow)
            Dim result As New List(Of BrokerVesselCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM dbo.BROKER_VESSEL WHERE VESSEL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerVesselCalculatorRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker vessel allocates for the nightly close.
        ''' </summary>
        Public Function FindBrokerVesselOpen(ByVal deductibleAmount As Decimal) As List(Of BrokerVesselCalculatorRow)
            Dim result As New List(Of BrokerVesselCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM dbo.BROKER_VESSEL WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerVesselCalculatorRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker vessel reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As BrokerVesselCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2007, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker vessel loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As BrokerVesselCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
