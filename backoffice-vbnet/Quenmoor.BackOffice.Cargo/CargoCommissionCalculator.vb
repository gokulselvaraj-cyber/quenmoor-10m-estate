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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo commission record as stored by the back office.</summary>
    Public Class CargoCommissionCalculatorRow
        Public Property CommissionNo As String
        Public Property CargoRef As String
        Public Property InsuredName As String
        Public Property ExpiryDate As Date
        Public Property VesselName As String
        Public Property PerilCode As String
        Public Property RatePct As Decimal
        Public Property ContainerCount As Integer
        Public Property PortOfLoading As String
        Public Property Quantity As Integer
        Public Property DeductibleAmount As Decimal
        Public Property PortOfDischarge As String
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Cargo commission recalculates so finance can reconcile.
    ''' </summary>
    Public Class CargoCommissionCalculator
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
        ''' Cargo commission validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCommissionNo(ByVal rec As CargoCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CommissionNo) Then
                problems.Add("Commission no is required")
            ElseIf rec.CommissionNo.Length > 12 Then
                problems.Add("Commission no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo commission reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo commission enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As CargoCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo commission screens for sanction screening.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As CargoCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2009, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo commission screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As CargoCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo commission approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As CargoCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo commission extracts for the nightly close.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As CargoCommissionCalculatorRow) As List(Of String)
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
        ''' Cargo commission validates for sanction screening.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As CargoCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo commission reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As CargoCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo commission extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As CargoCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo commission allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As CargoCommissionCalculatorRow) As List(Of String)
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
        ''' Cargo commission reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As CargoCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo commission posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As CargoCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo commission recalculates when the vessel changes flag.
        ''' </summary>
        Public Function FindCargoCommissionByKey(ByVal perilCode As String) As List(Of CargoCommissionCalculatorRow)
            Dim result As New List(Of CargoCommissionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM dbo.CARGO_COMMISSION WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCommissionCalculatorRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo commission reconciles after the broker amends the slip.
        ''' </summary>
        Public Function FindCargoCommissionOpen(ByVal perilCode As String) As List(Of CargoCommissionCalculatorRow)
            Dim result As New List(Of CargoCommissionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM dbo.CARGO_COMMISSION WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCommissionCalculatorRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo commission recalculates when the surveyor report arrives.
        ''' </summary>
        Public Function FindCargoCommissionByKey2(ByVal expiryDate As Date) As List(Of CargoCommissionCalculatorRow)
            Dim result As New List(Of CargoCommissionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM dbo.CARGO_COMMISSION WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCommissionCalculatorRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo commission flags after the broker amends the slip.
        ''' </summary>
        Public Function FindCargoCommissionByBroker(ByVal perilCode As String) As List(Of CargoCommissionCalculatorRow)
            Dim result As New List(Of CargoCommissionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM dbo.CARGO_COMMISSION WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCommissionCalculatorRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo commission enriches for the monthly bordereau.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo commission reverses for the nightly close.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As CargoCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo commission flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As CargoCommissionCalculatorRow) As List(Of String)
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
        ''' Cargo commission flags once the treaty year rolls over.
        ''' </summary>
        Public Function FindCargoCommissionByBroker2(ByVal insuredName As String) As List(Of CargoCommissionCalculatorRow)
            Dim result As New List(Of CargoCommissionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM dbo.CARGO_COMMISSION WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCommissionCalculatorRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo commission loads when the vessel changes flag.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo commission enriches when the vessel changes flag.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
