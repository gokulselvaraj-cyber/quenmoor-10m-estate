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

    ''' <summary>Emea inland warranty record as stored by the back office.</summary>
    Public Class EmeaInlandWarrantyServiceRow
        Public Property WarrantyNo As String
        Public Property InlandRef As String
        Public Property ReserveAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property VesselName As String
        Public Property TaxAmount As Decimal
        Public Property CurrencyCode As String
        Public Property StatusCode As String
        Public Property NetAmount As Decimal
        Public Property SettlementDate As Date
        Public Property ContainerCount As Integer
        Public Property GrossWeightKg As Decimal
        Public Property VoyageRef As String
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Emea inland warranty reconciles after the broker amends the slip.
    ''' </summary>
    Public Class EmeaInlandWarrantyService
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
        ''' Emea inland warranty reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateWarrantyNo(ByVal rec As EmeaInlandWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.WarrantyNo) Then
                problems.Add("Warranty no is required")
            ElseIf rec.WarrantyNo.Length > 12 Then
                problems.Add("Warranty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland warranty screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As EmeaInlandWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 16 Then
                problems.Add("Inland ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland warranty archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaInlandWarrantyServiceRow) As List(Of String)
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
        ''' Emea inland warranty flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaInlandWarrantyServiceRow) As List(Of String)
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
        ''' Emea inland warranty flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaInlandWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland warranty archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaInlandWarrantyServiceRow) As List(Of String)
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
        ''' Emea inland warranty extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaInlandWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland warranty approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaInlandWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland warranty extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaInlandWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland warranty posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaInlandWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2007, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland warranty reports on for sanction screening.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaInlandWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland warranty allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaInlandWarrantyServiceRow) As List(Of String)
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
        ''' Emea inland warranty reports on for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaInlandWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland warranty recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaInlandWarrantyServiceRow) As List(Of String)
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
        ''' Emea inland warranty reconciles so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaInlandWarrantyOpen(ByVal grossWeightKg As Decimal) As List(Of EmeaInlandWarrantyServiceRow)
            Dim result As New List(Of EmeaInlandWarrantyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, INLAND_REF, RESERVE_AMOUNT, SUM_INSURED, VESSEL_NAME FROM dbo.EMEA_INLAND_WARRANTY WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandWarrantyServiceRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland warranty extracts for sanction screening.
        ''' </summary>
        Public Function FindEmeaInlandWarrantyByPeriod(ByVal warrantyNo As String) As List(Of EmeaInlandWarrantyServiceRow)
            Dim result As New List(Of EmeaInlandWarrantyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, INLAND_REF, RESERVE_AMOUNT, SUM_INSURED, VESSEL_NAME FROM dbo.EMEA_INLAND_WARRANTY WHERE WARRANTY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", warrantyNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandWarrantyServiceRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland warranty screens for sanction screening.
        ''' </summary>
        Public Function FindEmeaInlandWarrantyByStatus(ByVal reserveAmount As Decimal) As List(Of EmeaInlandWarrantyServiceRow)
            Dim result As New List(Of EmeaInlandWarrantyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, INLAND_REF, RESERVE_AMOUNT, SUM_INSURED, VESSEL_NAME FROM dbo.EMEA_INLAND_WARRANTY WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandWarrantyServiceRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.SumInsured = rdr.GetDecimal(3)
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
