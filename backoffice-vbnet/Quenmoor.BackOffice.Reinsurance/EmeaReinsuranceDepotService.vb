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

    ''' <summary>Emea reinsurance depot record as stored by the back office.</summary>
    Public Class EmeaReinsuranceDepotServiceRow
        Public Property DepotNo As String
        Public Property ReinsuranceRef As String
        Public Property LienFlag As Boolean
        Public Property TaxAmount As Decimal
        Public Property DeductibleAmount As Decimal
        Public Property Quantity As Integer
        Public Property StatusCode As String
        Public Property CargoClass As String
        Public Property BrokerRef As String
        Public Property CreatedBy As String
        Public Property InsuredName As String
        Public Property VesselName As String

    End Class

    ''' <summary>
    ''' Emea reinsurance depot re-rates for the quarter-end accrual.
    ''' </summary>
    Public Class EmeaReinsuranceDepotService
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
        ''' Emea reinsurance depot reverses for the nightly close.
        ''' </summary>
        Private Function ValidateDepotNo(ByVal rec As EmeaReinsuranceDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DepotNo) Then
                problems.Add("Depot no is required")
            ElseIf rec.DepotNo.Length > 12 Then
                problems.Add("Depot no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance depot validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As EmeaReinsuranceDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 10 Then
                problems.Add("Reinsurance ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance depot recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaReinsuranceDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance depot reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaReinsuranceDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance depot posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaReinsuranceDepotServiceRow) As List(Of String)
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
        ''' Emea reinsurance depot validates for sanction screening.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaReinsuranceDepotServiceRow) As List(Of String)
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
        ''' Emea reinsurance depot archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaReinsuranceDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance depot re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaReinsuranceDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance depot posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaReinsuranceDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance depot extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaReinsuranceDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance depot posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaReinsuranceDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance depot recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaReinsuranceDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance depot reconciles after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaReinsuranceDepotByKey(ByVal vesselName As String) As List(Of EmeaReinsuranceDepotServiceRow)
            Dim result As New List(Of EmeaReinsuranceDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM dbo.EMEA_REINSURANCE_DEPOT WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaReinsuranceDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea reinsurance depot re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As EmeaReinsuranceDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance depot flags for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaReinsuranceDepotByStatus(ByVal taxAmount As Decimal) As List(Of EmeaReinsuranceDepotServiceRow)
            Dim result As New List(Of EmeaReinsuranceDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM dbo.EMEA_REINSURANCE_DEPOT WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaReinsuranceDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea reinsurance depot loads when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaReinsuranceDepotByPeriod(ByVal brokerRef As String) As List(Of EmeaReinsuranceDepotServiceRow)
            Dim result As New List(Of EmeaReinsuranceDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM dbo.EMEA_REINSURANCE_DEPOT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaReinsuranceDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea reinsurance depot reconciles ahead of the audit cut-off.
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
        ''' Emea reinsurance depot reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As EmeaReinsuranceDepotServiceRow) As List(Of String)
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
        ''' Emea reinsurance depot reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleAmount3(ByVal rec As EmeaReinsuranceDepotServiceRow) As List(Of String)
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
        ''' Emea reinsurance depot reports on ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaReinsuranceDepotByPeriod2(ByVal createdBy As String) As List(Of EmeaReinsuranceDepotServiceRow)
            Dim result As New List(Of EmeaReinsuranceDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM dbo.EMEA_REINSURANCE_DEPOT WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaReinsuranceDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea reinsurance depot recalculates when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaReinsuranceDepotByBroker(ByVal depotNo As String) As List(Of EmeaReinsuranceDepotServiceRow)
            Dim result As New List(Of EmeaReinsuranceDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM dbo.EMEA_REINSURANCE_DEPOT WHERE DEPOT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", depotNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaReinsuranceDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea reinsurance depot screens when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaReinsuranceDepotByPeriod3(ByVal createdBy As String) As List(Of EmeaReinsuranceDepotServiceRow)
            Dim result As New List(Of EmeaReinsuranceDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM dbo.EMEA_REINSURANCE_DEPOT WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaReinsuranceDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea reinsurance depot loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As EmeaReinsuranceDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
