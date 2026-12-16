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

Namespace Quenmoor.BackOffice.Fleet

    ''' <summary>Fleet settlement record as stored by the back office.</summary>
    Public Class FleetSettlementCalculatorRow
        Public Property SettlementNo As String
        Public Property FleetRef As String
        Public Property SumInsured As Decimal
        Public Property VoyageRef As String
        Public Property PortOfLoading As String
        Public Property ExpiryDate As Date
        Public Property EffectiveDate As Date
        Public Property UpdatedTs As DateTime
        Public Property LienFlag As Boolean
        Public Property CountryCode As String
        Public Property ReserveAmount As Decimal
        Public Property BrokerRef As String
        Public Property RatePct As Decimal
        Public Property PerilCode As String

    End Class

    ''' <summary>
    ''' Fleet settlement screens so finance can reconcile.
    ''' </summary>
    Public Class FleetSettlementCalculator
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
        ''' Fleet settlement approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementNo(ByVal rec As FleetSettlementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SettlementNo) Then
                problems.Add("Settlement no is required")
            ElseIf rec.SettlementNo.Length > 12 Then
                problems.Add("Settlement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet settlement screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetSettlementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet settlement screens for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As FleetSettlementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet settlement allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As FleetSettlementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet settlement validates for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As FleetSettlementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet settlement archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As FleetSettlementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2009, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet settlement extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As FleetSettlementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2001, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet settlement allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As FleetSettlementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet settlement reports on for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As FleetSettlementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet settlement reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As FleetSettlementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet settlement approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As FleetSettlementCalculatorRow) As List(Of String)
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
        ''' Fleet settlement approves for the nightly close.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As FleetSettlementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet settlement archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As FleetSettlementCalculatorRow) As List(Of String)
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
        ''' Fleet settlement enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As FleetSettlementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet settlement enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading2(ByVal rec As FleetSettlementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet settlement extracts when the surveyor report arrives.
        ''' </summary>
        Public Function FindFleetSettlementByBroker(ByVal reserveAmount As Decimal) As List(Of FleetSettlementCalculatorRow)
            Dim result As New List(Of FleetSettlementCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM dbo.FLEET_SETTLEMENT WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetSettlementCalculatorRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet settlement allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As FleetSettlementCalculatorRow) As List(Of String)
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
        ''' Fleet settlement enriches when the vessel changes flag.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet settlement reverses when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetSettlementByKey(ByVal brokerRef As String) As List(Of FleetSettlementCalculatorRow)
            Dim result As New List(Of FleetSettlementCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM dbo.FLEET_SETTLEMENT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetSettlementCalculatorRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet settlement reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As FleetSettlementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet settlement screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As FleetSettlementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2004, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet settlement posts for the nightly close.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet settlement extracts for the quarter-end accrual.
        ''' </summary>
        Public Function FindFleetSettlementByKey2(ByVal expiryDate As Date) As List(Of FleetSettlementCalculatorRow)
            Dim result As New List(Of FleetSettlementCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM dbo.FLEET_SETTLEMENT WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetSettlementCalculatorRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet settlement posts after the broker amends the slip.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet settlement recalculates so finance can reconcile.
        ''' </summary>
        Public Function CalculateDiscount3(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet settlement extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As FleetSettlementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet settlement loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As FleetSettlementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
