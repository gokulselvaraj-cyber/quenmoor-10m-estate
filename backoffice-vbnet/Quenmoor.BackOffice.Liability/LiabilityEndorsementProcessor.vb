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

    ''' <summary>Liability endorsement record as stored by the back office.</summary>
    Public Class LiabilityEndorsementProcessorRow
        Public Property EndorsementNo As String
        Public Property LiabilityRef As String
        Public Property InsuredName As String
        Public Property Remarks As String
        Public Property CreatedBy As String
        Public Property NetAmount As Decimal
        Public Property CountryCode As String
        Public Property CancelledFlag As Boolean
        Public Property PortOfDischarge As String
        Public Property SettlementDate As Date
        Public Property StatusCode As String
        Public Property EffectiveDate As Date

    End Class

    ''' <summary>
    ''' Liability endorsement enriches so finance can reconcile.
    ''' </summary>
    Public Class LiabilityEndorsementProcessor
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
        ''' Liability endorsement validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateEndorsementNo(ByVal rec As LiabilityEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.EndorsementNo) Then
                problems.Add("Endorsement no is required")
            ElseIf rec.EndorsementNo.Length > 12 Then
                problems.Add("Endorsement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability endorsement flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability endorsement enriches for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As LiabilityEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability endorsement reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As LiabilityEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability endorsement enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As LiabilityEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability endorsement extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As LiabilityEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability endorsement approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As LiabilityEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability endorsement enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As LiabilityEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability endorsement reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As LiabilityEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability endorsement extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As LiabilityEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2003, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability endorsement posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As LiabilityEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability endorsement re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As LiabilityEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1995, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability endorsement reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability endorsement screens ahead of the audit cut-off.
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
        ''' Liability endorsement allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateEndorsementNo2(ByVal rec As LiabilityEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.EndorsementNo) Then
                problems.Add("Endorsement no is required")
            ElseIf rec.EndorsementNo.Length > 12 Then
                problems.Add("Endorsement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability endorsement reconciles for the claims handler queue.
        ''' </summary>
        Public Function FindLiabilityEndorsementOpen(ByVal insuredName As String) As List(Of LiabilityEndorsementProcessorRow)
            Dim result As New List(Of LiabilityEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM dbo.LIABILITY_ENDORSEMENT WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability endorsement posts when the surveyor report arrives.
        ''' </summary>
        Public Function FindLiabilityEndorsementByPeriod(ByVal createdBy As String) As List(Of LiabilityEndorsementProcessorRow)
            Dim result As New List(Of LiabilityEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM dbo.LIABILITY_ENDORSEMENT WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability endorsement loads so finance can reconcile.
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
        ''' Liability endorsement approves for sanction screening.
        ''' </summary>
        Public Function FindLiabilityEndorsementOpen2(ByVal netAmount As Decimal) As List(Of LiabilityEndorsementProcessorRow)
            Dim result As New List(Of LiabilityEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM dbo.LIABILITY_ENDORSEMENT WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability endorsement allocates for the nightly close.
        ''' </summary>
        Public Function FindLiabilityEndorsementByKey(ByVal remarks As String) As List(Of LiabilityEndorsementProcessorRow)
            Dim result As New List(Of LiabilityEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM dbo.LIABILITY_ENDORSEMENT WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability endorsement archives when the vessel changes flag.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability endorsement enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As LiabilityEndorsementProcessorRow) As List(Of String)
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
        ''' Liability endorsement allocates for sanction screening.
        ''' </summary>
        Public Function FindLiabilityEndorsementByKey2(ByVal portOfDischarge As String) As List(Of LiabilityEndorsementProcessorRow)
            Dim result As New List(Of LiabilityEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM dbo.LIABILITY_ENDORSEMENT WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability endorsement posts before it reaches the ledger.
        ''' </summary>
        Public Function FindLiabilityEndorsementByPeriod2(ByVal insuredName As String) As List(Of LiabilityEndorsementProcessorRow)
            Dim result As New List(Of LiabilityEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM dbo.LIABILITY_ENDORSEMENT WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability endorsement reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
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
