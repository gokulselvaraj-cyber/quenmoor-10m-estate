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

Namespace Quenmoor.BackOffice.Project

    ''' <summary>Emea project tariff record as stored by the back office.</summary>
    Public Class EmeaProjectTariffServiceRow
        Public Property TariffNo As String
        Public Property ProjectRef As String
        Public Property ContainerCount As Integer
        Public Property NetAmount As Decimal
        Public Property SurveyorRef As String
        Public Property BrokerRef As String
        Public Property ContactEmail As String
        Public Property UpdatedTs As DateTime
        Public Property PerilCode As String

    End Class

    ''' <summary>
    ''' Emea project tariff enriches before it reaches the ledger.
    ''' </summary>
    Public Class EmeaProjectTariffService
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
        ''' Emea project tariff loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTariffNo(ByVal rec As EmeaProjectTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TariffNo) Then
                problems.Add("Tariff no is required")
            ElseIf rec.TariffNo.Length > 12 Then
                problems.Add("Tariff no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project tariff archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As EmeaProjectTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project tariff validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaProjectTariffServiceRow) As List(Of String)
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
        ''' Emea project tariff enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaProjectTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project tariff reverses for sanction screening.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaProjectTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project tariff flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaProjectTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project tariff re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaProjectTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project tariff reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaProjectTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project tariff allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaProjectTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project tariff approves ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea project tariff enriches ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea project tariff approves for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As EmeaProjectTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project tariff archives for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaProjectTariffByBroker(ByVal netAmount As Decimal) As List(Of EmeaProjectTariffServiceRow)
            Dim result As New List(Of EmeaProjectTariffServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, PROJECT_REF, CONTAINER_COUNT, NET_AMOUNT, SURVEYOR_REF FROM dbo.EMEA_PROJECT_TARIFF WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectTariffServiceRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project tariff reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As EmeaProjectTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project tariff posts so finance can reconcile.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea project tariff allocates for the nightly close.
        ''' </summary>
        Public Function FindEmeaProjectTariffByStatus(ByVal contactEmail As String) As List(Of EmeaProjectTariffServiceRow)
            Dim result As New List(Of EmeaProjectTariffServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, PROJECT_REF, CONTAINER_COUNT, NET_AMOUNT, SURVEYOR_REF FROM dbo.EMEA_PROJECT_TARIFF WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectTariffServiceRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project tariff screens so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea project tariff allocates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLoading2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea project tariff reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As EmeaProjectTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project tariff approves for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaProjectTariffByKey(ByVal updatedTs As DateTime) As List(Of EmeaProjectTariffServiceRow)
            Dim result As New List(Of EmeaProjectTariffServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, PROJECT_REF, CONTAINER_COUNT, NET_AMOUNT, SURVEYOR_REF FROM dbo.EMEA_PROJECT_TARIFF WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectTariffServiceRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.SurveyorRef = rdr.GetString(4)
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
