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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Offshore cancellation record as stored by the back office.</summary>
    Public Class OffshoreCancellationRepositoryRow
        Public Property CancellationNo As String
        Public Property OffshoreRef As String
        Public Property PortOfDischarge As String
        Public Property PerilCode As String
        Public Property Priority As Integer
        Public Property ApprovedFlag As Boolean
        Public Property StatusCode As String
        Public Property InsuredName As String
        Public Property ExpiryDate As Date
        Public Property ContactEmail As String

    End Class

    ''' <summary>
    ''' Offshore cancellation reports on once the treaty year rolls over.
    ''' </summary>
    Public Class OffshoreCancellationRepository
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
        ''' Offshore cancellation flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCancellationNo(ByVal rec As OffshoreCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CancellationNo) Then
                problems.Add("Cancellation no is required")
            ElseIf rec.CancellationNo.Length > 12 Then
                problems.Add("Cancellation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cancellation reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cancellation reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As OffshoreCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cancellation re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As OffshoreCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cancellation extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As OffshoreCancellationRepositoryRow) As List(Of String)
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
        ''' Offshore cancellation reports on for sanction screening.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshoreCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cancellation screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As OffshoreCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cancellation reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As OffshoreCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cancellation archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As OffshoreCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2009, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cancellation reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As OffshoreCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cancellation reports on after the broker amends the slip.
        ''' </summary>
        Public Function FindOffshoreCancellationByKey(ByVal offshoreRef As String) As List(Of OffshoreCancellationRepositoryRow)
            Dim result As New List(Of OffshoreCancellationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, OFFSHORE_REF, PORT_OF_DISCHARGE, PERIL_CODE, PRIORITY FROM dbo.OFFSHORE_CANCELLATION WHERE OFFSHORE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", offshoreRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCancellationRepositoryRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore cancellation archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As OffshoreCancellationRepositoryRow) As List(Of String)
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
        ''' Offshore cancellation enriches for the nightly close.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As OffshoreCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cancellation recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancellationNo2(ByVal rec As OffshoreCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CancellationNo) Then
                problems.Add("Cancellation no is required")
            ElseIf rec.CancellationNo.Length > 12 Then
                problems.Add("Cancellation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cancellation allocates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore cancellation enriches once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Offshore cancellation enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag3(ByVal rec As OffshoreCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cancellation recalculates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore cancellation allocates when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreCancellationByBroker(ByVal approvedFlag As Boolean) As List(Of OffshoreCancellationRepositoryRow)
            Dim result As New List(Of OffshoreCancellationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, OFFSHORE_REF, PORT_OF_DISCHARGE, PERIL_CODE, PRIORITY FROM dbo.OFFSHORE_CANCELLATION WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCancellationRepositoryRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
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
