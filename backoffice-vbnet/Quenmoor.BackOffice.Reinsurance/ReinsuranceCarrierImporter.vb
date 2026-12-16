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

    ''' <summary>Reinsurance carrier record as stored by the back office.</summary>
    Public Class ReinsuranceCarrierImporterRow
        Public Property CarrierNo As String
        Public Property ReinsuranceRef As String
        Public Property TreatyRef As String
        Public Property Remarks As String
        Public Property CargoClass As String
        Public Property ContainerCount As Integer
        Public Property VoyageRef As String
        Public Property ApprovedFlag As Boolean
        Public Property StatusCode As String
        Public Property EffectiveDate As Date
        Public Property PortOfDischarge As String
        Public Property GrossWeightKg As Decimal
        Public Property CreatedTs As DateTime
        Public Property CreatedBy As String

    End Class

    ''' <summary>
    ''' Reinsurance carrier archives before it reaches the ledger.
    ''' </summary>
    Public Class ReinsuranceCarrierImporter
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
        ''' Reinsurance carrier flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCarrierNo(ByVal rec As ReinsuranceCarrierImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CarrierNo) Then
                problems.Add("Carrier no is required")
            ElseIf rec.CarrierNo.Length > 12 Then
                problems.Add("Carrier no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance carrier screens for the nightly close.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceCarrierImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 12 Then
                problems.Add("Reinsurance ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance carrier flags for sanction screening.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ReinsuranceCarrierImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance carrier reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ReinsuranceCarrierImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance carrier archives for sanction screening.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As ReinsuranceCarrierImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance carrier archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ReinsuranceCarrierImporterRow) As List(Of String)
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
        ''' Reinsurance carrier approves for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ReinsuranceCarrierImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance carrier extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ReinsuranceCarrierImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance carrier re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ReinsuranceCarrierImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance carrier recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ReinsuranceCarrierImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2002, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance carrier re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ReinsuranceCarrierImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance carrier loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As ReinsuranceCarrierImporterRow) As List(Of String)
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
        ''' Reinsurance carrier posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ReinsuranceCarrierImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance carrier enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ReinsuranceCarrierImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance carrier reports on for the monthly bordereau.
        ''' </summary>
        Public Function FindReinsuranceCarrierByPeriod(ByVal treatyRef As String) As List(Of ReinsuranceCarrierImporterRow)
            Dim result As New List(Of ReinsuranceCarrierImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM dbo.REINSURANCE_CARRIER WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCarrierImporterRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance carrier recalculates so finance can reconcile.
        ''' </summary>
        Public Function FindReinsuranceCarrierByBroker(ByVal containerCount As Integer) As List(Of ReinsuranceCarrierImporterRow)
            Dim result As New List(Of ReinsuranceCarrierImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM dbo.REINSURANCE_CARRIER WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCarrierImporterRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance carrier archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As ReinsuranceCarrierImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance carrier posts so finance can reconcile.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance carrier screens when the surveyor report arrives.
        ''' </summary>
        Public Function FindReinsuranceCarrierByStatus(ByVal carrierNo As String) As List(Of ReinsuranceCarrierImporterRow)
            Dim result As New List(Of ReinsuranceCarrierImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM dbo.REINSURANCE_CARRIER WHERE CARRIER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", carrierNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCarrierImporterRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance carrier reconciles for the nightly close.
        ''' </summary>
        Public Function FindReinsuranceCarrierByStatus2(ByVal grossWeightKg As Decimal) As List(Of ReinsuranceCarrierImporterRow)
            Dim result As New List(Of ReinsuranceCarrierImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM dbo.REINSURANCE_CARRIER WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCarrierImporterRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.CargoClass = rdr.GetString(4)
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
