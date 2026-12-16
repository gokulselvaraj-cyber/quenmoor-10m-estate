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
    Public Class OffshoreAdjusterProcessorRow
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
    ''' Offshore adjuster reconciles after the broker amends the slip.
    ''' </summary>
    Public Class OffshoreAdjusterProcessor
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
        ''' Offshore adjuster enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateAdjusterNo(ByVal rec As OffshoreAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AdjusterNo) Then
                problems.Add("Adjuster no is required")
            ElseIf rec.AdjusterNo.Length > 12 Then
                problems.Add("Adjuster no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore adjuster posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 10 Then
                problems.Add("Offshore ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore adjuster archives for the nightly close.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshoreAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore adjuster re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreAdjusterProcessorRow) As List(Of String)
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
        ''' Offshore adjuster approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As OffshoreAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore adjuster recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As OffshoreAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore adjuster approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreAdjusterProcessorRow) As List(Of String)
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
        ''' Offshore adjuster extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As OffshoreAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore adjuster re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As OffshoreAdjusterProcessorRow) As List(Of String)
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
        ''' Offshore adjuster posts for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As OffshoreAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore adjuster approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As OffshoreAdjusterProcessorRow) As List(Of String)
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
        ''' Offshore adjuster reverses once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshoreAdjusterByKey(ByVal cargoClass As String) As List(Of OffshoreAdjusterProcessorRow)
            Dim result As New List(Of OffshoreAdjusterProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, OFFSHORE_REF, APPROVED_FLAG, CONTAINER_COUNT, CARGO_CLASS FROM dbo.OFFSHORE_ADJUSTER WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreAdjusterProcessorRow()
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

        ''' <summary>
        ''' Offshore adjuster approves after the broker amends the slip.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore adjuster screens for sanction screening.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore adjuster enriches after the broker amends the slip.
        ''' </summary>
        Public Function FindOffshoreAdjusterByBroker(ByVal adjusterNo As String) As List(Of OffshoreAdjusterProcessorRow)
            Dim result As New List(Of OffshoreAdjusterProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, OFFSHORE_REF, APPROVED_FLAG, CONTAINER_COUNT, CARGO_CLASS FROM dbo.OFFSHORE_ADJUSTER WHERE ADJUSTER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", adjusterNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreAdjusterProcessorRow()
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
