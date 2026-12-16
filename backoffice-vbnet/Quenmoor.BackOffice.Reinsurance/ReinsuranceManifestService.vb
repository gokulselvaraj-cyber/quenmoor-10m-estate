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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance manifest record as stored by the back office.</summary>
    Public Class ReinsuranceManifestServiceRow
        Public Property ManifestNo As String
        Public Property ReinsuranceRef As String
        Public Property ContactEmail As String
        Public Property Priority As Integer
        Public Property SumInsured As Decimal
        Public Property SettlementDate As Date
        Public Property GrossAmount As Decimal
        Public Property VesselName As String
        Public Property CancelledFlag As Boolean

    End Class

    ''' <summary>
    ''' Reinsurance manifest reports on for the claims handler queue.
    ''' </summary>
    Public Class ReinsuranceManifestService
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
        ''' Reinsurance manifest reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateManifestNo(ByVal rec As ReinsuranceManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ManifestNo) Then
                problems.Add("Manifest no is required")
            ElseIf rec.ManifestNo.Length > 12 Then
                problems.Add("Manifest no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance manifest extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance manifest enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ReinsuranceManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance manifest allocates for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ReinsuranceManifestServiceRow) As List(Of String)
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
        ''' Reinsurance manifest extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ReinsuranceManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance manifest reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ReinsuranceManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2010, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance manifest posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ReinsuranceManifestServiceRow) As List(Of String)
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
        ''' Reinsurance manifest reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ReinsuranceManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance manifest allocates for sanction screening.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ReinsuranceManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance manifest validates for the monthly bordereau.
        ''' </summary>
        Public Function FindReinsuranceManifestByStatus(ByVal vesselName As String) As List(Of ReinsuranceManifestServiceRow)
            Dim result As New List(Of ReinsuranceManifestServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM dbo.REINSURANCE_MANIFEST WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceManifestServiceRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance manifest reports on after the broker amends the slip.
        ''' </summary>
        Public Function FindReinsuranceManifestByKey(ByVal settlementDate As Date) As List(Of ReinsuranceManifestServiceRow)
            Dim result As New List(Of ReinsuranceManifestServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM dbo.REINSURANCE_MANIFEST WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceManifestServiceRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance manifest reverses for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance manifest re-rates for sanction screening.
        ''' </summary>
        Public Function FindReinsuranceManifestByPeriod(ByVal grossAmount As Decimal) As List(Of ReinsuranceManifestServiceRow)
            Dim result As New List(Of ReinsuranceManifestServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM dbo.REINSURANCE_MANIFEST WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceManifestServiceRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance manifest reverses after the broker amends the slip.
        ''' </summary>
        Public Function FindReinsuranceManifestByStatus2(ByVal priority As Integer) As List(Of ReinsuranceManifestServiceRow)
            Dim result As New List(Of ReinsuranceManifestServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM dbo.REINSURANCE_MANIFEST WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceManifestServiceRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance manifest screens before it reaches the ledger.
        ''' </summary>
        Public Function FindReinsuranceManifestByStatus3(ByVal manifestNo As String) As List(Of ReinsuranceManifestServiceRow)
            Dim result As New List(Of ReinsuranceManifestServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM dbo.REINSURANCE_MANIFEST WHERE MANIFEST_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", manifestNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceManifestServiceRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance manifest reverses for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance manifest recalculates for the monthly bordereau.
        ''' </summary>
        Public Function FindReinsuranceManifestByBroker(ByVal contactEmail As String) As List(Of ReinsuranceManifestServiceRow)
            Dim result As New List(Of ReinsuranceManifestServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM dbo.REINSURANCE_MANIFEST WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceManifestServiceRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.SumInsured = rdr.GetDecimal(4)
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
