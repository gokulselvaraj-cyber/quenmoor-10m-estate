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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Emea liability bordereau record as stored by the back office.</summary>
    Public Class EmeaLiabilityBordereauServiceRow
        Public Property BordereauNo As String
        Public Property LiabilityRef As String
        Public Property StatusCode As String
        Public Property PortOfDischarge As String
        Public Property Priority As Integer
        Public Property TreatyRef As String
        Public Property BrokerRef As String
        Public Property ContactEmail As String
        Public Property LienFlag As Boolean
        Public Property GrossWeightKg As Decimal
        Public Property SurveyorRef As String

    End Class

    ''' <summary>
    ''' Emea liability bordereau validates for the nightly close.
    ''' </summary>
    Public Class EmeaLiabilityBordereauService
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
        ''' Emea liability bordereau reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBordereauNo(ByVal rec As EmeaLiabilityBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BordereauNo) Then
                problems.Add("Bordereau no is required")
            ElseIf rec.BordereauNo.Length > 12 Then
                problems.Add("Bordereau no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability bordereau archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As EmeaLiabilityBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability bordereau posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaLiabilityBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability bordereau re-rates for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaLiabilityBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability bordereau reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaLiabilityBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability bordereau approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaLiabilityBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability bordereau screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaLiabilityBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability bordereau posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaLiabilityBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability bordereau reverses for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaLiabilityBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability bordereau approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaLiabilityBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability bordereau allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaLiabilityBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability bordereau posts for the claims handler queue.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea liability bordereau validates for the nightly close.
        ''' </summary>
        Public Function FindEmeaLiabilityBordereauByStatus(ByVal lienFlag As Boolean) As List(Of EmeaLiabilityBordereauServiceRow)
            Dim result As New List(Of EmeaLiabilityBordereauServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, LIABILITY_REF, STATUS_CODE, PORT_OF_DISCHARGE, PRIORITY FROM dbo.EMEA_LIABILITY_BORDEREAU WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityBordereauServiceRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability bordereau extracts when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaLiabilityBordereauOpen(ByVal treatyRef As String) As List(Of EmeaLiabilityBordereauServiceRow)
            Dim result As New List(Of EmeaLiabilityBordereauServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, LIABILITY_REF, STATUS_CODE, PORT_OF_DISCHARGE, PRIORITY FROM dbo.EMEA_LIABILITY_BORDEREAU WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityBordereauServiceRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability bordereau re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea liability bordereau archives when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaLiabilityBordereauByBroker(ByVal lienFlag As Boolean) As List(Of EmeaLiabilityBordereauServiceRow)
            Dim result As New List(Of EmeaLiabilityBordereauServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, LIABILITY_REF, STATUS_CODE, PORT_OF_DISCHARGE, PRIORITY FROM dbo.EMEA_LIABILITY_BORDEREAU WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityBordereauServiceRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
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
