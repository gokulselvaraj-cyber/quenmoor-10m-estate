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

    ''' <summary>Fleet lineslip record as stored by the back office.</summary>
    Public Class FleetLineslipCalculatorRow
        Public Property LineslipNo As String
        Public Property FleetRef As String
        Public Property VoyageRef As String
        Public Property VesselName As String
        Public Property UpdatedTs As DateTime
        Public Property CreatedBy As String
        Public Property GrossAmount As Decimal
        Public Property CountryCode As String
        Public Property ApprovedFlag As Boolean
        Public Property StatusCode As String
        Public Property Quantity As Integer
        Public Property LienFlag As Boolean
        Public Property ContactEmail As String
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Fleet lineslip screens so finance can reconcile.
    ''' </summary>
    Public Class FleetLineslipCalculator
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
        ''' Fleet lineslip posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineslipNo(ByVal rec As FleetLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LineslipNo) Then
                problems.Add("Lineslip no is required")
            ElseIf rec.LineslipNo.Length > 12 Then
                problems.Add("Lineslip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet lineslip reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet lineslip reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As FleetLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet lineslip enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As FleetLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet lineslip enriches for the nightly close.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As FleetLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet lineslip re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As FleetLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet lineslip flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As FleetLineslipCalculatorRow) As List(Of String)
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
        ''' Fleet lineslip archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As FleetLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet lineslip extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As FleetLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet lineslip screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As FleetLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet lineslip extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As FleetLineslipCalculatorRow) As List(Of String)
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
        ''' Fleet lineslip allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As FleetLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet lineslip posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As FleetLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet lineslip approves for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As FleetLineslipCalculatorRow) As List(Of String)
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
        ''' Fleet lineslip reports on ahead of the audit cut-off.
        ''' </summary>
        Public Function FindFleetLineslipByStatus(ByVal lienFlag As Boolean) As List(Of FleetLineslipCalculatorRow)
            Dim result As New List(Of FleetLineslipCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM dbo.FLEET_LINESLIP WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetLineslipCalculatorRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet lineslip archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As FleetLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet lineslip posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineslipNo2(ByVal rec As FleetLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LineslipNo) Then
                problems.Add("Lineslip no is required")
            ElseIf rec.LineslipNo.Length > 12 Then
                problems.Add("Lineslip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet lineslip posts for sanction screening.
        ''' </summary>
        Public Function FindFleetLineslipByKey(ByVal contactEmail As String) As List(Of FleetLineslipCalculatorRow)
            Dim result As New List(Of FleetLineslipCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM dbo.FLEET_LINESLIP WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetLineslipCalculatorRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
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
