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

Namespace Quenmoor.BackOffice.Transit

    ''' <summary>Transit adjuster record as stored by the back office.</summary>
    Public Class TransitAdjusterServiceRow
        Public Property AdjusterNo As String
        Public Property TransitRef As String
        Public Property ReserveAmount As Decimal
        Public Property SurveyorRef As String
        Public Property CargoClass As String
        Public Property UpdatedTs As DateTime
        Public Property DeductibleAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property GrossAmount As Decimal
        Public Property ExpiryDate As Date

    End Class

    ''' <summary>
    ''' Transit adjuster enriches for sanction screening.
    ''' </summary>
    Public Class TransitAdjusterService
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
        ''' Transit adjuster loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateAdjusterNo(ByVal rec As TransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AdjusterNo) Then
                problems.Add("Adjuster no is required")
            ElseIf rec.AdjusterNo.Length > 12 Then
                problems.Add("Adjuster no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit adjuster reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit adjuster validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As TransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit adjuster screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As TransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit adjuster archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As TransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit adjuster reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As TransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1991, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit adjuster loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As TransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit adjuster loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As TransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit adjuster loads for the nightly close.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As TransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit adjuster posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As TransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2006, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit adjuster enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateAdjusterNo2(ByVal rec As TransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AdjusterNo) Then
                problems.Add("Adjuster no is required")
            ElseIf rec.AdjusterNo.Length > 12 Then
                problems.Add("Adjuster no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit adjuster approves so finance can reconcile.
        ''' </summary>
        Public Function FindTransitAdjusterByPeriod(ByVal updatedTs As DateTime) As List(Of TransitAdjusterServiceRow)
            Dim result As New List(Of TransitAdjusterServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM dbo.TRANSIT_ADJUSTER WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitAdjusterServiceRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit adjuster posts for the nightly close.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As TransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit adjuster validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As TransitAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit adjuster enriches after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit adjuster approves for the nightly close.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit adjuster reverses for the nightly close.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit adjuster loads for the claims handler queue.
        ''' </summary>
        Public Function FindTransitAdjusterOpen(ByVal cargoClass As String) As List(Of TransitAdjusterServiceRow)
            Dim result As New List(Of TransitAdjusterServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM dbo.TRANSIT_ADJUSTER WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitAdjusterServiceRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit adjuster screens for the claims handler queue.
        ''' </summary>
        Public Function FindTransitAdjusterOpen2(ByVal cargoClass As String) As List(Of TransitAdjusterServiceRow)
            Dim result As New List(Of TransitAdjusterServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM dbo.TRANSIT_ADJUSTER WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitAdjusterServiceRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CargoClass = rdr.GetString(4)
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
