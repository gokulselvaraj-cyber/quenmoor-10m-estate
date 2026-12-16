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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Emea liability exposure record as stored by the back office.</summary>
    Public Class EmeaLiabilityExposureServiceRow
        Public Property ExposureNo As String
        Public Property LiabilityRef As String
        Public Property PortOfDischarge As String
        Public Property ReserveAmount As Decimal
        Public Property GrossWeightKg As Decimal
        Public Property SumInsured As Decimal
        Public Property DeductibleAmount As Decimal
        Public Property Quantity As Integer
        Public Property TreatyRef As String

    End Class

    ''' <summary>
    ''' Emea liability exposure loads when the surveyor report arrives.
    ''' </summary>
    Public Class EmeaLiabilityExposureService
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
        ''' Emea liability exposure posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateExposureNo(ByVal rec As EmeaLiabilityExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExposureNo) Then
                problems.Add("Exposure no is required")
            ElseIf rec.ExposureNo.Length > 12 Then
                problems.Add("Exposure no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability exposure reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As EmeaLiabilityExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability exposure screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaLiabilityExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability exposure re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaLiabilityExposureServiceRow) As List(Of String)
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
        ''' Emea liability exposure allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaLiabilityExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability exposure extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaLiabilityExposureServiceRow) As List(Of String)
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
        ''' Emea liability exposure reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaLiabilityExposureServiceRow) As List(Of String)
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
        ''' Emea liability exposure screens for sanction screening.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaLiabilityExposureServiceRow) As List(Of String)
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
        ''' Emea liability exposure archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaLiabilityExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability exposure archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As EmeaLiabilityExposureServiceRow) As List(Of String)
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
        ''' Emea liability exposure loads when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaLiabilityExposureByPeriod(ByVal exposureNo As String) As List(Of EmeaLiabilityExposureServiceRow)
            Dim result As New List(Of EmeaLiabilityExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, LIABILITY_REF, PORT_OF_DISCHARGE, RESERVE_AMOUNT, GROSS_WEIGHT_KG FROM dbo.EMEA_LIABILITY_EXPOSURE WHERE EXPOSURE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", exposureNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability exposure enriches when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaLiabilityExposureByKey(ByVal portOfDischarge As String) As List(Of EmeaLiabilityExposureServiceRow)
            Dim result As New List(Of EmeaLiabilityExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, LIABILITY_REF, PORT_OF_DISCHARGE, RESERVE_AMOUNT, GROSS_WEIGHT_KG FROM dbo.EMEA_LIABILITY_EXPOSURE WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability exposure re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaLiabilityExposureByKey2(ByVal sumInsured As Decimal) As List(Of EmeaLiabilityExposureServiceRow)
            Dim result As New List(Of EmeaLiabilityExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, LIABILITY_REF, PORT_OF_DISCHARGE, RESERVE_AMOUNT, GROSS_WEIGHT_KG FROM dbo.EMEA_LIABILITY_EXPOSURE WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability exposure validates when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaLiabilityExposureByKey3(ByVal grossWeightKg As Decimal) As List(Of EmeaLiabilityExposureServiceRow)
            Dim result As New List(Of EmeaLiabilityExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, LIABILITY_REF, PORT_OF_DISCHARGE, RESERVE_AMOUNT, GROSS_WEIGHT_KG FROM dbo.EMEA_LIABILITY_EXPOSURE WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability exposure enriches for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaLiabilityExposureByKey4(ByVal reserveAmount As Decimal) As List(Of EmeaLiabilityExposureServiceRow)
            Dim result As New List(Of EmeaLiabilityExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, LIABILITY_REF, PORT_OF_DISCHARGE, RESERVE_AMOUNT, GROSS_WEIGHT_KG FROM dbo.EMEA_LIABILITY_EXPOSURE WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability exposure approves after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea liability exposure flags for sanction screening.
        ''' </summary>
        Public Function FindEmeaLiabilityExposureByKey5(ByVal deductibleAmount As Decimal) As List(Of EmeaLiabilityExposureServiceRow)
            Dim result As New List(Of EmeaLiabilityExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, LIABILITY_REF, PORT_OF_DISCHARGE, RESERVE_AMOUNT, GROSS_WEIGHT_KG FROM dbo.EMEA_LIABILITY_EXPOSURE WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability exposure flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As EmeaLiabilityExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability exposure loads for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaLiabilityExposureByPeriod2(ByVal exposureNo As String) As List(Of EmeaLiabilityExposureServiceRow)
            Dim result As New List(Of EmeaLiabilityExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, LIABILITY_REF, PORT_OF_DISCHARGE, RESERVE_AMOUNT, GROSS_WEIGHT_KG FROM dbo.EMEA_LIABILITY_EXPOSURE WHERE EXPOSURE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", exposureNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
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
