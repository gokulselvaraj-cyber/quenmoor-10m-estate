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

    ''' <summary>Inland clause record as stored by the back office.</summary>
    Public Class InlandClauseImporterRow
        Public Property ClauseNo As String
        Public Property InlandRef As String
        Public Property ExpiryDate As Date
        Public Property ApprovedFlag As Boolean
        Public Property CancelledFlag As Boolean
        Public Property TaxAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property PortOfDischarge As String
        Public Property VoyageRef As String
        Public Property UpdatedTs As DateTime

    End Class

    ''' <summary>
    ''' Inland clause archives for the monthly bordereau.
    ''' </summary>
    Public Class InlandClauseImporter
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
        ''' Inland clause re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateClauseNo(ByVal rec As InlandClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClauseNo) Then
                problems.Add("Clause no is required")
            ElseIf rec.ClauseNo.Length > 12 Then
                problems.Add("Clause no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland clause reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 16 Then
                problems.Add("Inland ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland clause reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As InlandClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1998, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland clause re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As InlandClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland clause approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As InlandClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland clause loads for the nightly close.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As InlandClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland clause flags for sanction screening.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As InlandClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1992, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland clause extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As InlandClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland clause recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As InlandClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland clause posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As InlandClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1993, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland clause archives when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland clause screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As InlandClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1999, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland clause approves when the surveyor report arrives.
        ''' </summary>
        Public Function FindInlandClauseByPeriod(ByVal clauseNo As String) As List(Of InlandClauseImporterRow)
            Dim result As New List(Of InlandClauseImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, CANCELLED_FLAG FROM dbo.INLAND_CLAUSE WHERE CLAUSE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", clauseNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandClauseImporterRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland clause flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateUpdatedTs3(ByVal rec As InlandClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1993, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland clause recalculates before it reaches the ledger.
        ''' </summary>
        Public Function FindInlandClauseByPeriod2(ByVal updatedTs As DateTime) As List(Of InlandClauseImporterRow)
            Dim result As New List(Of InlandClauseImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, CANCELLED_FLAG FROM dbo.INLAND_CLAUSE WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandClauseImporterRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland clause flags for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As InlandClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland clause reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As InlandClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1996, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland clause re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs4(ByVal rec As InlandClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland clause extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateExpiryDate3(ByVal rec As InlandClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2002, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland clause reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As InlandClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2006, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland clause allocates so finance can reconcile.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland clause enriches before it reaches the ledger.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland clause screens when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland clause loads when the vessel changes flag.
        ''' </summary>
        Public Function FindInlandClauseByStatus(ByVal inlandRef As String) As List(Of InlandClauseImporterRow)
            Dim result As New List(Of InlandClauseImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, CANCELLED_FLAG FROM dbo.INLAND_CLAUSE WHERE INLAND_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inlandRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandClauseImporterRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland clause reports on when the surveyor report arrives.
        ''' </summary>
        Public Function FindInlandClauseByKey(ByVal portOfDischarge As String) As List(Of InlandClauseImporterRow)
            Dim result As New List(Of InlandClauseImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, CANCELLED_FLAG FROM dbo.INLAND_CLAUSE WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandClauseImporterRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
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
