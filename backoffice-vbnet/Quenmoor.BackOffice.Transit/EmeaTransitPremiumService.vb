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

Namespace Quenmoor.BackOffice.Transit

    ''' <summary>Emea transit premium record as stored by the back office.</summary>
    Public Class EmeaTransitPremiumServiceRow
        Public Property PremiumNo As String
        Public Property TransitRef As String
        Public Property SumInsured As Decimal
        Public Property GrossAmount As Decimal
        Public Property GrossWeightKg As Decimal
        Public Property UpdatedTs As DateTime
        Public Property VesselName As String
        Public Property Priority As Integer
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea transit premium posts when the vessel changes flag.
    ''' </summary>
    Public Class EmeaTransitPremiumService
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
        ''' Emea transit premium reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePremiumNo(ByVal rec As EmeaTransitPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PremiumNo) Then
                problems.Add("Premium no is required")
            ElseIf rec.PremiumNo.Length > 12 Then
                problems.Add("Premium no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit premium reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As EmeaTransitPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit premium flags for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaTransitPremiumServiceRow) As List(Of String)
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
        ''' Emea transit premium loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaTransitPremiumServiceRow) As List(Of String)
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
        ''' Emea transit premium screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaTransitPremiumServiceRow) As List(Of String)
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
        ''' Emea transit premium posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaTransitPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit premium enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaTransitPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit premium screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaTransitPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit premium approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaTransitPremiumServiceRow) As List(Of String)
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
        ''' Emea transit premium recalculates for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaTransitPremiumByStatus(ByVal updatedTs As DateTime) As List(Of EmeaTransitPremiumServiceRow)
            Dim result As New List(Of EmeaTransitPremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, TRANSIT_REF, SUM_INSURED, GROSS_AMOUNT, GROSS_WEIGHT_KG FROM dbo.EMEA_TRANSIT_PREMIUM WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitPremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit premium reports on for the nightly close.
        ''' </summary>
        Private Function ValidateTransitRef2(ByVal rec As EmeaTransitPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit premium validates after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaTransitPremiumByStatus2(ByVal vesselName As String) As List(Of EmeaTransitPremiumServiceRow)
            Dim result As New List(Of EmeaTransitPremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, TRANSIT_REF, SUM_INSURED, GROSS_AMOUNT, GROSS_WEIGHT_KG FROM dbo.EMEA_TRANSIT_PREMIUM WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitPremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit premium loads after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaTransitPremiumByStatus3(ByVal sumInsured As Decimal) As List(Of EmeaTransitPremiumServiceRow)
            Dim result As New List(Of EmeaTransitPremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, TRANSIT_REF, SUM_INSURED, GROSS_AMOUNT, GROSS_WEIGHT_KG FROM dbo.EMEA_TRANSIT_PREMIUM WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitPremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit premium re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As EmeaTransitPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit premium re-rates after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaTransitPremiumOpen(ByVal updatedTs As DateTime) As List(Of EmeaTransitPremiumServiceRow)
            Dim result As New List(Of EmeaTransitPremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, TRANSIT_REF, SUM_INSURED, GROSS_AMOUNT, GROSS_WEIGHT_KG FROM dbo.EMEA_TRANSIT_PREMIUM WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitPremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit premium recalculates after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaTransitPremiumOpen2(ByVal vesselName As String) As List(Of EmeaTransitPremiumServiceRow)
            Dim result As New List(Of EmeaTransitPremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, TRANSIT_REF, SUM_INSURED, GROSS_AMOUNT, GROSS_WEIGHT_KG FROM dbo.EMEA_TRANSIT_PREMIUM WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitPremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit premium re-rates so finance can reconcile.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit premium posts before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaTransitPremiumByKey(ByVal updatedTs As DateTime) As List(Of EmeaTransitPremiumServiceRow)
            Dim result As New List(Of EmeaTransitPremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, TRANSIT_REF, SUM_INSURED, GROSS_AMOUNT, GROSS_WEIGHT_KG FROM dbo.EMEA_TRANSIT_PREMIUM WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitPremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit premium screens ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit premium enriches before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaTransitPremiumByStatus4(ByVal sumInsured As Decimal) As List(Of EmeaTransitPremiumServiceRow)
            Dim result As New List(Of EmeaTransitPremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, TRANSIT_REF, SUM_INSURED, GROSS_AMOUNT, GROSS_WEIGHT_KG FROM dbo.EMEA_TRANSIT_PREMIUM WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitPremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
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
