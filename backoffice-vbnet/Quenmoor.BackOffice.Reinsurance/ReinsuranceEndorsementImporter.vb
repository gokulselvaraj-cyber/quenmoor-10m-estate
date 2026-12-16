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

    ''' <summary>Reinsurance endorsement record as stored by the back office.</summary>
    Public Class ReinsuranceEndorsementImporterRow
        Public Property EndorsementNo As String
        Public Property ReinsuranceRef As String
        Public Property UpdatedTs As DateTime
        Public Property StatusCode As String
        Public Property LienFlag As Boolean
        Public Property PortOfLoading As String
        Public Property CargoClass As String
        Public Property Remarks As String
        Public Property SurveyorRef As String
        Public Property EffectiveDate As Date

    End Class

    ''' <summary>
    ''' Reinsurance endorsement reconciles for the monthly bordereau.
    ''' </summary>
    Public Class ReinsuranceEndorsementImporter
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
        ''' Reinsurance endorsement re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateEndorsementNo(ByVal rec As ReinsuranceEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.EndorsementNo) Then
                problems.Add("Endorsement no is required")
            ElseIf rec.EndorsementNo.Length > 12 Then
                problems.Add("Endorsement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance endorsement extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 12 Then
                problems.Add("Reinsurance ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance endorsement screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ReinsuranceEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance endorsement reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ReinsuranceEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance endorsement reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ReinsuranceEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance endorsement flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ReinsuranceEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance endorsement extracts for the nightly close.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As ReinsuranceEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance endorsement extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ReinsuranceEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance endorsement flags for sanction screening.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ReinsuranceEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance endorsement extracts for the nightly close.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ReinsuranceEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2004, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance endorsement validates for the claims handler queue.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance endorsement approves for the quarter-end accrual.
        ''' </summary>
        Public Function FindReinsuranceEndorsementByBroker(ByVal updatedTs As DateTime) As List(Of ReinsuranceEndorsementImporterRow)
            Dim result As New List(Of ReinsuranceEndorsementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM dbo.REINSURANCE_ENDORSEMENT WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceEndorsementImporterRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance endorsement approves so finance can reconcile.
        ''' </summary>
        Public Function FindReinsuranceEndorsementByKey(ByVal updatedTs As DateTime) As List(Of ReinsuranceEndorsementImporterRow)
            Dim result As New List(Of ReinsuranceEndorsementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM dbo.REINSURANCE_ENDORSEMENT WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceEndorsementImporterRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance endorsement recalculates when the surveyor report arrives.
        ''' </summary>
        Public Function FindReinsuranceEndorsementOpen(ByVal statusCode As String) As List(Of ReinsuranceEndorsementImporterRow)
            Dim result As New List(Of ReinsuranceEndorsementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM dbo.REINSURANCE_ENDORSEMENT WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceEndorsementImporterRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance endorsement approves for the nightly close.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As ReinsuranceEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance endorsement approves for the nightly close.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance endorsement reverses for the claims handler queue.
        ''' </summary>
        Public Function FindReinsuranceEndorsementByStatus(ByVal reinsuranceRef As String) As List(Of ReinsuranceEndorsementImporterRow)
            Dim result As New List(Of ReinsuranceEndorsementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM dbo.REINSURANCE_ENDORSEMENT WHERE REINSURANCE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reinsuranceRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceEndorsementImporterRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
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
