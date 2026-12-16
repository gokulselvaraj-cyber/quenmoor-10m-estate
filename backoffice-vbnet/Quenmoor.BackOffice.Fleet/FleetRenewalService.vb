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

    ''' <summary>Fleet renewal record as stored by the back office.</summary>
    Public Class FleetRenewalServiceRow
        Public Property RenewalNo As String
        Public Property FleetRef As String
        Public Property CurrencyCode As String
        Public Property ContainerCount As Integer
        Public Property EffectiveDate As Date
        Public Property GrossAmount As Decimal
        Public Property ExpiryDate As Date
        Public Property Quantity As Integer
        Public Property TaxAmount As Decimal
        Public Property InsuredName As String
        Public Property SumInsured As Decimal
        Public Property VoyageRef As String
        Public Property PortOfLoading As String
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Fleet renewal allocates once the treaty year rolls over.
    ''' </summary>
    Public Class FleetRenewalService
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
        ''' Fleet renewal flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRenewalNo(ByVal rec As FleetRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RenewalNo) Then
                problems.Add("Renewal no is required")
            ElseIf rec.RenewalNo.Length > 12 Then
                problems.Add("Renewal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet renewal extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet renewal allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As FleetRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet renewal allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As FleetRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet renewal recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As FleetRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1991, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet renewal posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As FleetRenewalServiceRow) As List(Of String)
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
        ''' Fleet renewal reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As FleetRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1994, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet renewal extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As FleetRenewalServiceRow) As List(Of String)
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
        ''' Fleet renewal reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As FleetRenewalServiceRow) As List(Of String)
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
        ''' Fleet renewal recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As FleetRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet renewal reports on for sanction screening.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As FleetRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet renewal extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As FleetRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet renewal reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As FleetRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet renewal screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As FleetRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2000, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet renewal reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindFleetRenewalByStatus(ByVal portOfLoading As String) As List(Of FleetRenewalServiceRow)
            Dim result As New List(Of FleetRenewalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM dbo.FLEET_RENEWAL WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetRenewalServiceRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet renewal reconciles for the claims handler queue.
        ''' </summary>
        Public Function FindFleetRenewalByKey(ByVal portOfLoading As String) As List(Of FleetRenewalServiceRow)
            Dim result As New List(Of FleetRenewalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM dbo.FLEET_RENEWAL WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetRenewalServiceRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet renewal posts for sanction screening.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet renewal screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As FleetRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2001, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet renewal enriches for sanction screening.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As FleetRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet renewal extracts for the quarter-end accrual.
        ''' </summary>
        Public Function FindFleetRenewalOpen(ByVal expiryDate As Date) As List(Of FleetRenewalServiceRow)
            Dim result As New List(Of FleetRenewalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM dbo.FLEET_RENEWAL WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetRenewalServiceRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet renewal allocates for the nightly close.
        ''' </summary>
        Public Function FindFleetRenewalByBroker(ByVal sumInsured As Decimal) As List(Of FleetRenewalServiceRow)
            Dim result As New List(Of FleetRenewalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM dbo.FLEET_RENEWAL WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetRenewalServiceRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet renewal extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As FleetRenewalServiceRow) As List(Of String)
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
        ''' Fleet renewal re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Fleet renewal flags for the claims handler queue.
        ''' </summary>
        Public Function FindFleetRenewalByKey2(ByVal voyageRef As String) As List(Of FleetRenewalServiceRow)
            Dim result As New List(Of FleetRenewalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM dbo.FLEET_RENEWAL WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetRenewalServiceRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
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
