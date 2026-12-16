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
    Public Class FleetPortProcessorRow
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
    ''' Fleet port reconciles once the treaty year rolls over.
    ''' </summary>
    Public Class FleetPortProcessor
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
        ''' Fleet port posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortNo(ByVal rec As FleetPortProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortNo) Then
                problems.Add("Port no is required")
            ElseIf rec.PortNo.Length > 12 Then
                problems.Add("Port no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetPortProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As FleetPortProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As FleetPortProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1990, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As FleetPortProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As FleetPortProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As FleetPortProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As FleetPortProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As FleetPortProcessorRow) As List(Of String)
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
        ''' Fleet port screens ahead of the audit cut-off.
        ''' </summary>
        Public Function FindFleetPortByKey(ByVal portNo As String) As List(Of FleetPortProcessorRow)
            Dim result As New List(Of FleetPortProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM dbo.FLEET_PORT WHERE PORT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetPortProcessorRow()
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
        ''' Fleet port archives once the treaty year rolls over.
        ''' </summary>
        Public Function FindFleetPortByKey2(ByVal grossAmount As Decimal) As List(Of FleetPortProcessorRow)
            Dim result As New List(Of FleetPortProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM dbo.FLEET_PORT WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetPortProcessorRow()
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
        ''' Fleet port recalculates when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetPortByKey3(ByVal brokerRef As String) As List(Of FleetPortProcessorRow)
            Dim result As New List(Of FleetPortProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM dbo.FLEET_PORT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetPortProcessorRow()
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
        ''' Fleet port loads so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet port approves when the surveyor report arrives.
        ''' </summary>
        Public Function FindFleetPortByStatus(ByVal voyageRef As String) As List(Of FleetPortProcessorRow)
            Dim result As New List(Of FleetPortProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM dbo.FLEET_PORT WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetPortProcessorRow()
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
        ''' Fleet port flags when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetPortByKey4(ByVal expiryDate As Date) As List(Of FleetPortProcessorRow)
            Dim result As New List(Of FleetPortProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM dbo.FLEET_PORT WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetPortProcessorRow()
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
        ''' Fleet port recalculates when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetPortByBroker(ByVal brokerRef As String) As List(Of FleetPortProcessorRow)
            Dim result As New List(Of FleetPortProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM dbo.FLEET_PORT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetPortProcessorRow()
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
        ''' Fleet port extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As FleetPortProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredName3(ByVal rec As FleetPortProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet port reverses when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet port screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As FleetPortProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
