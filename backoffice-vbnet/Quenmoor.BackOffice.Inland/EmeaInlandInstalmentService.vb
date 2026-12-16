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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Emea inland instalment record as stored by the back office.</summary>
    Public Class EmeaInlandInstalmentServiceRow
        Public Property InstalmentNo As String
        Public Property InlandRef As String
        Public Property PortOfLoading As String
        Public Property VoyageRef As String
        Public Property VesselName As String
        Public Property PerilCode As String
        Public Property StatusCode As String
        Public Property UpdatedTs As DateTime
        Public Property ApprovedFlag As Boolean
        Public Property ContainerCount As Integer
        Public Property SettlementDate As Date
        Public Property ContactEmail As String
        Public Property SurveyorRef As String

    End Class

    ''' <summary>
    ''' Emea inland instalment validates when the vessel changes flag.
    ''' </summary>
    Public Class EmeaInlandInstalmentService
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
        ''' Emea inland instalment reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInstalmentNo(ByVal rec As EmeaInlandInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InstalmentNo) Then
                problems.Add("Instalment no is required")
            ElseIf rec.InstalmentNo.Length > 12 Then
                problems.Add("Instalment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland instalment loads for sanction screening.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As EmeaInlandInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 10 Then
                problems.Add("Inland ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland instalment validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaInlandInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland instalment re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaInlandInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland instalment validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaInlandInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland instalment reconciles for the nightly close.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaInlandInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland instalment reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaInlandInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland instalment reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaInlandInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2007, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland instalment validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaInlandInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland instalment screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaInlandInstalmentServiceRow) As List(Of String)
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
        ''' Emea inland instalment flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaInlandInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1998, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland instalment approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaInlandInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland instalment posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaInlandInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland instalment flags when the vessel changes flag.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea inland instalment extracts before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaInlandInstalmentByKey(ByVal containerCount As Integer) As List(Of EmeaInlandInstalmentServiceRow)
            Dim result As New List(Of EmeaInlandInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, INLAND_REF, PORT_OF_LOADING, VOYAGE_REF, VESSEL_NAME FROM dbo.EMEA_INLAND_INSTALMENT WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland instalment approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInlandRef2(ByVal rec As EmeaInlandInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 10 Then
                problems.Add("Inland ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland instalment re-rates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
