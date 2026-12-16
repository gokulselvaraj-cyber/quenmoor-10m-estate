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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Offshore adjuster record as stored by the back office.</summary>
    Public Class OffshoreAdjusterServiceRow
        Public Property AdjusterNo As String
        Public Property OffshoreRef As String
        Public Property ApprovedFlag As Boolean
        Public Property ContainerCount As Integer
        Public Property CargoClass As String
        Public Property CreatedTs As DateTime
        Public Property ReserveAmount As Decimal
        Public Property Quantity As Integer
        Public Property Priority As Integer
        Public Property ContactEmail As String

    End Class

    ''' <summary>
    ''' Offshore adjuster loads for the monthly bordereau.
    ''' </summary>
    Public Class OffshoreAdjusterService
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
        ''' Offshore adjuster extracts for the nightly close.
        ''' </summary>
        Private Function ValidateAdjusterNo(ByVal rec As OffshoreAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AdjusterNo) Then
                problems.Add("Adjuster no is required")
            ElseIf rec.AdjusterNo.Length > 12 Then
                problems.Add("Adjuster no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore adjuster approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 10 Then
                problems.Add("Offshore ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore adjuster extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshoreAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore adjuster reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreAdjusterServiceRow) As List(Of String)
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
        ''' Offshore adjuster reverses for sanction screening.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As OffshoreAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore adjuster screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As OffshoreAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1997, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore adjuster reverses for sanction screening.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreAdjusterServiceRow) As List(Of String)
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
        ''' Offshore adjuster re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As OffshoreAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore adjuster re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As OffshoreAdjusterServiceRow) As List(Of String)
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
        ''' Offshore adjuster reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As OffshoreAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore adjuster recalculates when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreAdjusterByKey(ByVal contactEmail As String) As List(Of OffshoreAdjusterServiceRow)
            Dim result As New List(Of OffshoreAdjusterServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, OFFSHORE_REF, APPROVED_FLAG, CONTAINER_COUNT, CARGO_CLASS FROM dbo.OFFSHORE_ADJUSTER WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreAdjusterServiceRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.ContainerCount = rdr.GetInt32(3)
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
