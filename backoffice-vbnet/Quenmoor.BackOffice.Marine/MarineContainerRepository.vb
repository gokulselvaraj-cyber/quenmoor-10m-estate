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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Marine container record as stored by the back office.</summary>
    Public Class MarineContainerRepositoryRow
        Public Property ContainerNo As String
        Public Property MarineRef As String
        Public Property VoyageRef As String
        Public Property ApprovedFlag As Boolean
        Public Property PerilCode As String
        Public Property ReserveAmount As Decimal
        Public Property Quantity As Integer
        Public Property GrossAmount As Decimal
        Public Property BrokerRef As String
        Public Property ContactEmail As String

    End Class

    ''' <summary>
    ''' Marine container loads ahead of the audit cut-off.
    ''' </summary>
    Public Class MarineContainerRepository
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
        ''' Marine container validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContainerNo(ByVal rec As MarineContainerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContainerNo) Then
                problems.Add("Container no is required")
            ElseIf rec.ContainerNo.Length > 12 Then
                problems.Add("Container no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine container loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineContainerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 12 Then
                problems.Add("Marine ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine container allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As MarineContainerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine container allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As MarineContainerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine container approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As MarineContainerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine container reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As MarineContainerRepositoryRow) As List(Of String)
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
        ''' Marine container archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As MarineContainerRepositoryRow) As List(Of String)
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
        ''' Marine container posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As MarineContainerRepositoryRow) As List(Of String)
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
        ''' Marine container allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As MarineContainerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine container re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As MarineContainerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine container re-rates for the claims handler queue.
        ''' </summary>
        Public Function FindMarineContainerByStatus(ByVal perilCode As String) As List(Of MarineContainerRepositoryRow)
            Dim result As New List(Of MarineContainerRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM dbo.MARINE_CONTAINER WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineContainerRepositoryRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine container extracts when the surveyor report arrives.
        ''' </summary>
        Public Function FindMarineContainerByKey(ByVal brokerRef As String) As List(Of MarineContainerRepositoryRow)
            Dim result As New List(Of MarineContainerRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM dbo.MARINE_CONTAINER WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineContainerRepositoryRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine container validates before it reaches the ledger.
        ''' </summary>
        Public Function FindMarineContainerByKey2(ByVal containerNo As String) As List(Of MarineContainerRepositoryRow)
            Dim result As New List(Of MarineContainerRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM dbo.MARINE_CONTAINER WHERE CONTAINER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineContainerRepositoryRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.PerilCode = rdr.GetString(4)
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
