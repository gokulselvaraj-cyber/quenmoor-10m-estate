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

Namespace Quenmoor.BackOffice.Fleet

    ''' <summary>Fleet adjuster record as stored by the back office.</summary>
    Public Class FleetAdjusterProcessorRow
        Public Property AdjusterNo As String
        Public Property FleetRef As String
        Public Property LienFlag As Boolean
        Public Property GrossAmount As Decimal
        Public Property ReserveAmount As Decimal
        Public Property TreatyRef As String
        Public Property ContactEmail As String
        Public Property CreatedTs As DateTime
        Public Property VoyageRef As String
        Public Property SurveyorRef As String
        Public Property ApprovedFlag As Boolean
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Fleet adjuster extracts for the nightly close.
    ''' </summary>
    Public Class FleetAdjusterProcessor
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
        ''' Fleet adjuster re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateAdjusterNo(ByVal rec As FleetAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AdjusterNo) Then
                problems.Add("Adjuster no is required")
            ElseIf rec.AdjusterNo.Length > 12 Then
                problems.Add("Adjuster no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet adjuster approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet adjuster screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As FleetAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet adjuster posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As FleetAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet adjuster screens for sanction screening.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As FleetAdjusterProcessorRow) As List(Of String)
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
        ''' Fleet adjuster validates for sanction screening.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As FleetAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet adjuster reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As FleetAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet adjuster validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As FleetAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet adjuster posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As FleetAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet adjuster archives for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As FleetAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet adjuster posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As FleetAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet adjuster reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As FleetAdjusterProcessorRow) As List(Of String)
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
        ''' Fleet adjuster reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateAdjusterNo2(ByVal rec As FleetAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AdjusterNo) Then
                problems.Add("Adjuster no is required")
            ElseIf rec.AdjusterNo.Length > 12 Then
                problems.Add("Adjuster no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet adjuster validates so finance can reconcile.
        ''' </summary>
        Public Function FindFleetAdjusterOpen(ByVal lienFlag As Boolean) As List(Of FleetAdjusterProcessorRow)
            Dim result As New List(Of FleetAdjusterProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM dbo.FLEET_ADJUSTER WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetAdjusterProcessorRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet adjuster reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As FleetAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet adjuster recalculates for the monthly bordereau.
        ''' </summary>
        Public Function FindFleetAdjusterByPeriod(ByVal contactEmail As String) As List(Of FleetAdjusterProcessorRow)
            Dim result As New List(Of FleetAdjusterProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM dbo.FLEET_ADJUSTER WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetAdjusterProcessorRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet adjuster recalculates for the monthly bordereau.
        ''' </summary>
        Public Function FindFleetAdjusterByPeriod2(ByVal lienFlag As Boolean) As List(Of FleetAdjusterProcessorRow)
            Dim result As New List(Of FleetAdjusterProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM dbo.FLEET_ADJUSTER WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetAdjusterProcessorRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet adjuster archives for the monthly bordereau.
        ''' </summary>
        Public Function FindFleetAdjusterByStatus(ByVal lienFlag As Boolean) As List(Of FleetAdjusterProcessorRow)
            Dim result As New List(Of FleetAdjusterProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM dbo.FLEET_ADJUSTER WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetAdjusterProcessorRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet adjuster flags when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetAdjusterByBroker(ByVal createdTs As DateTime) As List(Of FleetAdjusterProcessorRow)
            Dim result As New List(Of FleetAdjusterProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM dbo.FLEET_ADJUSTER WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetAdjusterProcessorRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet adjuster flags once the treaty year rolls over.
        ''' </summary>
        Public Function FindFleetAdjusterByBroker2(ByVal approvedFlag As Boolean) As List(Of FleetAdjusterProcessorRow)
            Dim result As New List(Of FleetAdjusterProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM dbo.FLEET_ADJUSTER WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetAdjusterProcessorRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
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
