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

    ''' <summary>Inland retrocession record as stored by the back office.</summary>
    Public Class InlandRetrocessionImporterRow
        Public Property RetrocessionNo As String
        Public Property InlandRef As String
        Public Property SettlementDate As Date
        Public Property PortOfDischarge As String
        Public Property ContactEmail As String
        Public Property PortOfLoading As String
        Public Property LienFlag As Boolean
        Public Property VesselName As String
        Public Property TreatyRef As String
        Public Property ExpiryDate As Date
        Public Property UpdatedTs As DateTime
        Public Property RatePct As Decimal
        Public Property SumInsured As Decimal

    End Class

    ''' <summary>
    ''' Inland retrocession recalculates once the treaty year rolls over.
    ''' </summary>
    Public Class InlandRetrocessionImporter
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
        ''' Inland retrocession approves for sanction screening.
        ''' </summary>
        Private Function ValidateRetrocessionNo(ByVal rec As InlandRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RetrocessionNo) Then
                problems.Add("Retrocession no is required")
            ElseIf rec.RetrocessionNo.Length > 12 Then
                problems.Add("Retrocession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 10 Then
                problems.Add("Inland ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As InlandRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2004, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As InlandRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As InlandRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession loads so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As InlandRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession loads for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As InlandRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As InlandRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As InlandRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession reports on for sanction screening.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As InlandRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2006, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As InlandRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1993, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As InlandRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As InlandRetrocessionImporterRow) As List(Of String)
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
        ''' Inland retrocession archives after the broker amends the slip.
        ''' </summary>
        Public Function FindInlandRetrocessionByStatus(ByVal retrocessionNo As String) As List(Of InlandRetrocessionImporterRow)
            Dim result As New List(Of InlandRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM dbo.INLAND_RETROCESSION WHERE RETROCESSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", retrocessionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland retrocession validates once the treaty year rolls over.
        ''' </summary>
        Public Function FindInlandRetrocessionByKey(ByVal updatedTs As DateTime) As List(Of InlandRetrocessionImporterRow)
            Dim result As New List(Of InlandRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM dbo.INLAND_RETROCESSION WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland retrocession validates for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As InlandRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession approves for the nightly close.
        ''' </summary>
        Public Function FindInlandRetrocessionByStatus2(ByVal sumInsured As Decimal) As List(Of InlandRetrocessionImporterRow)
            Dim result As New List(Of InlandRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM dbo.INLAND_RETROCESSION WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland retrocession recalculates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Inland retrocession archives once the treaty year rolls over.
        ''' </summary>
        Public Function FindInlandRetrocessionByBroker(ByVal treatyRef As String) As List(Of InlandRetrocessionImporterRow)
            Dim result As New List(Of InlandRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM dbo.INLAND_RETROCESSION WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland retrocession screens so finance can reconcile.
        ''' </summary>
        Public Function FindInlandRetrocessionByStatus3(ByVal retrocessionNo As String) As List(Of InlandRetrocessionImporterRow)
            Dim result As New List(Of InlandRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM dbo.INLAND_RETROCESSION WHERE RETROCESSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", retrocessionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland retrocession flags after the broker amends the slip.
        ''' </summary>
        Public Function FindInlandRetrocessionByPeriod(ByVal vesselName As String) As List(Of InlandRetrocessionImporterRow)
            Dim result As New List(Of InlandRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM dbo.INLAND_RETROCESSION WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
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
