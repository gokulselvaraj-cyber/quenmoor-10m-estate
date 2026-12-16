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

    ''' <summary>Emea marine container record as stored by the back office.</summary>
    Public Class EmeaMarineContainerServiceRow
        Public Property ContainerNo As String
        Public Property MarineRef As String
        Public Property LineCount As Integer
        Public Property PerilCode As String
        Public Property EffectiveDate As Date
        Public Property ReserveAmount As Decimal
        Public Property Priority As Integer
        Public Property PortOfDischarge As String
        Public Property ContactEmail As String
        Public Property VesselName As String
        Public Property BrokerRef As String
        Public Property LienFlag As Boolean

    End Class

    ''' <summary>
    ''' Emea marine container extracts when the surveyor report arrives.
    ''' </summary>
    Public Class EmeaMarineContainerService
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
        ''' Emea marine container archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerNo(ByVal rec As EmeaMarineContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContainerNo) Then
                problems.Add("Container no is required")
            ElseIf rec.ContainerNo.Length > 12 Then
                problems.Add("Container no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine container reverses for sanction screening.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As EmeaMarineContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 12 Then
                problems.Add("Marine ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine container flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaMarineContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine container approves for the nightly close.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaMarineContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine container enriches for the nightly close.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaMarineContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2003, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine container enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaMarineContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine container allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaMarineContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine container recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaMarineContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine container approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaMarineContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine container reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaMarineContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine container screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaMarineContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine container enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaMarineContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine container recalculates before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaMarineContainerByStatus(ByVal lienFlag As Boolean) As List(Of EmeaMarineContainerServiceRow)
            Dim result As New List(Of EmeaMarineContainerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, MARINE_REF, LINE_COUNT, PERIL_CODE, EFFECTIVE_DATE FROM dbo.EMEA_MARINE_CONTAINER WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineContainerServiceRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.PerilCode = rdr.GetString(3)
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
