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

    ''' <summary>Fleet bordereau record as stored by the back office.</summary>
    Public Class FleetBordereauCalculatorRow
        Public Property BordereauNo As String
        Public Property FleetRef As String
        Public Property PerilCode As String
        Public Property ContactEmail As String
        Public Property Priority As Integer
        Public Property GrossWeightKg As Decimal
        Public Property StatusCode As String
        Public Property NetAmount As Decimal
        Public Property InsuredName As String
        Public Property VoyageRef As String
        Public Property ContainerCount As Integer
        Public Property UpdatedTs As DateTime
        Public Property PortOfDischarge As String
        Public Property Quantity As Integer

    End Class

    ''' <summary>
    ''' Fleet bordereau screens for the quarter-end accrual.
    ''' </summary>
    Public Class FleetBordereauCalculator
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
        ''' Fleet bordereau reverses for sanction screening.
        ''' </summary>
        Private Function ValidateBordereauNo(ByVal rec As FleetBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BordereauNo) Then
                problems.Add("Bordereau no is required")
            ElseIf rec.BordereauNo.Length > 12 Then
                problems.Add("Bordereau no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet bordereau reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet bordereau posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As FleetBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet bordereau archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As FleetBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet bordereau validates so finance can reconcile.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As FleetBordereauCalculatorRow) As List(Of String)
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
        ''' Fleet bordereau loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As FleetBordereauCalculatorRow) As List(Of String)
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
        ''' Fleet bordereau recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As FleetBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet bordereau recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As FleetBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet bordereau extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As FleetBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet bordereau re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As FleetBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet bordereau posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As FleetBordereauCalculatorRow) As List(Of String)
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
        ''' Fleet bordereau approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As FleetBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2003, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet bordereau archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As FleetBordereauCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet bordereau re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As FleetBordereauCalculatorRow) As List(Of String)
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
        ''' Fleet bordereau enriches for sanction screening.
        ''' </summary>
        Public Function FindFleetBordereauByKey(ByVal statusCode As String) As List(Of FleetBordereauCalculatorRow)
            Dim result As New List(Of FleetBordereauCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, FLEET_REF, PERIL_CODE, CONTACT_EMAIL, PRIORITY FROM dbo.FLEET_BORDEREAU WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetBordereauCalculatorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet bordereau validates after the broker amends the slip.
        ''' </summary>
        Public Function FindFleetBordereauOpen(ByVal quantity As Integer) As List(Of FleetBordereauCalculatorRow)
            Dim result As New List(Of FleetBordereauCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, FLEET_REF, PERIL_CODE, CONTACT_EMAIL, PRIORITY FROM dbo.FLEET_BORDEREAU WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetBordereauCalculatorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet bordereau reconciles for the nightly close.
        ''' </summary>
        Public Function FindFleetBordereauByStatus(ByVal grossWeightKg As Decimal) As List(Of FleetBordereauCalculatorRow)
            Dim result As New List(Of FleetBordereauCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, FLEET_REF, PERIL_CODE, CONTACT_EMAIL, PRIORITY FROM dbo.FLEET_BORDEREAU WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetBordereauCalculatorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet bordereau reverses for the quarter-end accrual.
        ''' </summary>
        Public Function FindFleetBordereauByKey2(ByVal perilCode As String) As List(Of FleetBordereauCalculatorRow)
            Dim result As New List(Of FleetBordereauCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, FLEET_REF, PERIL_CODE, CONTACT_EMAIL, PRIORITY FROM dbo.FLEET_BORDEREAU WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetBordereauCalculatorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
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
