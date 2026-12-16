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

    ''' <summary>Broker warranty record as stored by the back office.</summary>
    Public Class BrokerWarrantyImporterRow
        Public Property WarrantyNo As String
        Public Property BrokerRef As String
        Public Property InsuredName As String
        Public Property ContainerCount As Integer
        Public Property VesselName As String
        Public Property SumInsured As Decimal
        Public Property PortOfDischarge As String
        Public Property DeductibleAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property ContactEmail As String
        Public Property ApprovedFlag As Boolean
        Public Property VoyageRef As String

    End Class

    ''' <summary>
    ''' Broker warranty re-rates for the nightly close.
    ''' </summary>
    Public Class BrokerWarrantyImporter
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
        ''' Broker warranty screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateWarrantyNo(ByVal rec As BrokerWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.WarrantyNo) Then
                problems.Add("Warranty no is required")
            ElseIf rec.WarrantyNo.Length > 12 Then
                problems.Add("Warranty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker warranty reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 10 Then
                problems.Add("Broker ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker warranty enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As BrokerWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker warranty validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As BrokerWarrantyImporterRow) As List(Of String)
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
        ''' Broker warranty reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As BrokerWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker warranty re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As BrokerWarrantyImporterRow) As List(Of String)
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
        ''' Broker warranty reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As BrokerWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker warranty reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As BrokerWarrantyImporterRow) As List(Of String)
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
        ''' Broker warranty approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As BrokerWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker warranty screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As BrokerWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker warranty validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As BrokerWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker warranty approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As BrokerWarrantyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker warranty re-rates after the broker amends the slip.
        ''' </summary>
        Public Function FindBrokerWarrantyByBroker(ByVal deductibleAmount As Decimal) As List(Of BrokerWarrantyImporterRow)
            Dim result As New List(Of BrokerWarrantyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM dbo.BROKER_WARRANTY WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerWarrantyImporterRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker warranty recalculates for the nightly close.
        ''' </summary>
        Public Function FindBrokerWarrantyByKey(ByVal approvedFlag As Boolean) As List(Of BrokerWarrantyImporterRow)
            Dim result As New List(Of BrokerWarrantyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM dbo.BROKER_WARRANTY WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerWarrantyImporterRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker warranty reverses so finance can reconcile.
        ''' </summary>
        Public Function FindBrokerWarrantyByKey2(ByVal sumInsured As Decimal) As List(Of BrokerWarrantyImporterRow)
            Dim result As New List(Of BrokerWarrantyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM dbo.BROKER_WARRANTY WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerWarrantyImporterRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker warranty loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindBrokerWarrantyOpen(ByVal containerCount As Integer) As List(Of BrokerWarrantyImporterRow)
            Dim result As New List(Of BrokerWarrantyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM dbo.BROKER_WARRANTY WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerWarrantyImporterRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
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
