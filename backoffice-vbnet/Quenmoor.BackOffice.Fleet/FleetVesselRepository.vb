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

    ''' <summary>Fleet vessel record as stored by the back office.</summary>
    Public Class FleetVesselRepositoryRow
        Public Property VesselNo As String
        Public Property FleetRef As String
        Public Property EffectiveDate As Date
        Public Property SumInsured As Decimal
        Public Property InsuredName As String
        Public Property GrossWeightKg As Decimal
        Public Property PortOfDischarge As String
        Public Property ApprovedFlag As Boolean
        Public Property ContactEmail As String
        Public Property BrokerRef As String

    End Class

    ''' <summary>
    ''' Fleet vessel loads when the surveyor report arrives.
    ''' </summary>
    Public Class FleetVesselRepository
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
        ''' Fleet vessel flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselNo(ByVal rec As FleetVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselNo) Then
                problems.Add("Vessel no is required")
            ElseIf rec.VesselNo.Length > 12 Then
                problems.Add("Vessel no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet vessel extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet vessel reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As FleetVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2006, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet vessel flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As FleetVesselRepositoryRow) As List(Of String)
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
        ''' Fleet vessel screens for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As FleetVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet vessel loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As FleetVesselRepositoryRow) As List(Of String)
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
        ''' Fleet vessel extracts for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As FleetVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet vessel screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As FleetVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet vessel flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As FleetVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet vessel loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As FleetVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet vessel validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As FleetVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1996, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet vessel allocates for the monthly bordereau.
        ''' </summary>
        Public Function FindFleetVesselByPeriod(ByVal brokerRef As String) As List(Of FleetVesselRepositoryRow)
            Dim result As New List(Of FleetVesselRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM dbo.FLEET_VESSEL WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetVesselRepositoryRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet vessel screens so finance can reconcile.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet vessel approves for the claims handler queue.
        ''' </summary>
        Public Function FindFleetVesselByPeriod2(ByVal vesselNo As String) As List(Of FleetVesselRepositoryRow)
            Dim result As New List(Of FleetVesselRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM dbo.FLEET_VESSEL WHERE VESSEL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetVesselRepositoryRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet vessel posts for the quarter-end accrual.
        ''' </summary>
        Public Function FindFleetVesselByKey(ByVal contactEmail As String) As List(Of FleetVesselRepositoryRow)
            Dim result As New List(Of FleetVesselRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM dbo.FLEET_VESSEL WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetVesselRepositoryRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet vessel re-rates for sanction screening.
        ''' </summary>
        Public Function FindFleetVesselByStatus(ByVal contactEmail As String) As List(Of FleetVesselRepositoryRow)
            Dim result As New List(Of FleetVesselRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM dbo.FLEET_VESSEL WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetVesselRepositoryRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet vessel recalculates for the nightly close.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet vessel loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindFleetVesselByBroker(ByVal vesselNo As String) As List(Of FleetVesselRepositoryRow)
            Dim result As New List(Of FleetVesselRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM dbo.FLEET_VESSEL WHERE VESSEL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetVesselRepositoryRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet vessel reports on for sanction screening.
        ''' </summary>
        Public Function CalculateLoading2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet vessel re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function FindFleetVesselByStatus2(ByVal vesselNo As String) As List(Of FleetVesselRepositoryRow)
            Dim result As New List(Of FleetVesselRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM dbo.FLEET_VESSEL WHERE VESSEL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetVesselRepositoryRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet vessel recalculates for the claims handler queue.
        ''' </summary>
        Public Function FindFleetVesselByKey2(ByVal brokerRef As String) As List(Of FleetVesselRepositoryRow)
            Dim result As New List(Of FleetVesselRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM dbo.FLEET_VESSEL WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetVesselRepositoryRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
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
