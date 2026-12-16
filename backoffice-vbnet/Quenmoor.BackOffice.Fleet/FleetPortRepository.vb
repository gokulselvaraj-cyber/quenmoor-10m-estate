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

    ''' <summary>Fleet port record as stored by the back office.</summary>
    Public Class FleetPortRepositoryRow
        Public Property PortNo As String
        Public Property FleetRef As String
        Public Property ContactEmail As String
        Public Property ExpiryDate As Date
        Public Property PerilCode As String
        Public Property VoyageRef As String
        Public Property InsuredName As String
        Public Property BrokerRef As String
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Fleet port recalculates for the nightly close.
    ''' </summary>
    Public Class FleetPortRepository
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
        ''' Fleet port posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortNo(ByVal rec As FleetPortRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortNo) Then
                problems.Add("Port no is required")
            ElseIf rec.PortNo.Length > 12 Then
                problems.Add("Port no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetPortRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As FleetPortRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As FleetPortRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1995, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As FleetPortRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As FleetPortRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As FleetPortRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As FleetPortRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As FleetPortRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port validates for the monthly bordereau.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet port reverses for the quarter-end accrual.
        ''' </summary>
        Public Function FindFleetPortByStatus(ByVal perilCode As String) As List(Of FleetPortRepositoryRow)
            Dim result As New List(Of FleetPortRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM dbo.FLEET_PORT WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetPortRepositoryRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet port reverses so finance can reconcile.
        ''' </summary>
        Public Function FindFleetPortByKey(ByVal contactEmail As String) As List(Of FleetPortRepositoryRow)
            Dim result As New List(Of FleetPortRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM dbo.FLEET_PORT WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetPortRepositoryRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet port reverses when the vessel changes flag.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet port loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindFleetPortByStatus2(ByVal grossAmount As Decimal) As List(Of FleetPortRepositoryRow)
            Dim result As New List(Of FleetPortRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM dbo.FLEET_PORT WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetPortRepositoryRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet port flags so finance can reconcile.
        ''' </summary>
        Public Function FindFleetPortOpen(ByVal perilCode As String) As List(Of FleetPortRepositoryRow)
            Dim result As New List(Of FleetPortRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM dbo.FLEET_PORT WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetPortRepositoryRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet port approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As FleetPortRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port loads so finance can reconcile.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet port validates for sanction screening.
        ''' </summary>
        Public Function FindFleetPortByBroker(ByVal expiryDate As Date) As List(Of FleetPortRepositoryRow)
            Dim result As New List(Of FleetPortRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM dbo.FLEET_PORT WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetPortRepositoryRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet port screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As FleetPortRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1994, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port allocates for sanction screening.
        ''' </summary>
        Private Function ValidatePortNo2(ByVal rec As FleetPortRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortNo) Then
                problems.Add("Port no is required")
            ElseIf rec.PortNo.Length > 12 Then
                problems.Add("Port no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port flags when the surveyor report arrives.
        ''' </summary>
        Public Function FindFleetPortByBroker2(ByVal insuredName As String) As List(Of FleetPortRepositoryRow)
            Dim result As New List(Of FleetPortRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM dbo.FLEET_PORT WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetPortRepositoryRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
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
