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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo instalment record as stored by the back office.</summary>
    Public Class CargoInstalmentRepositoryRow
        Public Property InstalmentNo As String
        Public Property CargoRef As String
        Public Property CargoClass As String
        Public Property CancelledFlag As Boolean
        Public Property SettlementDate As Date
        Public Property ExpiryDate As Date
        Public Property StatusCode As String
        Public Property SurveyorRef As String
        Public Property ApprovedFlag As Boolean
        Public Property CreatedBy As String
        Public Property Quantity As Integer
        Public Property GrossWeightKg As Decimal
        Public Property RatePct As Decimal
        Public Property PortOfDischarge As String

    End Class

    ''' <summary>
    ''' Cargo instalment posts so finance can reconcile.
    ''' </summary>
    Public Class CargoInstalmentRepository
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
        ''' Cargo instalment reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInstalmentNo(ByVal rec As CargoInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InstalmentNo) Then
                problems.Add("Instalment no is required")
            ElseIf rec.InstalmentNo.Length > 12 Then
                problems.Add("Instalment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo instalment posts for the nightly close.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo instalment archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As CargoInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo instalment reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As CargoInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo instalment flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As CargoInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2007, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo instalment recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As CargoInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2009, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo instalment enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As CargoInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo instalment loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As CargoInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo instalment recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As CargoInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo instalment allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As CargoInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo instalment flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As CargoInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo instalment enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As CargoInstalmentRepositoryRow) As List(Of String)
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
        ''' Cargo instalment archives for the nightly close.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As CargoInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo instalment reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As CargoInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo instalment reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As CargoInstalmentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo instalment validates for the claims handler queue.
        ''' </summary>
        Public Function FindCargoInstalmentByKey(ByVal cargoRef As String) As List(Of CargoInstalmentRepositoryRow)
            Dim result As New List(Of CargoInstalmentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM dbo.CARGO_INSTALMENT WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoInstalmentRepositoryRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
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
