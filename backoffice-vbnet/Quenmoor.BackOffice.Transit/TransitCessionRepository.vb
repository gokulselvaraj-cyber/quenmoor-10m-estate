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

    ''' <summary>Transit cession record as stored by the back office.</summary>
    Public Class TransitCessionRepositoryRow
        Public Property CessionNo As String
        Public Property TransitRef As String
        Public Property CargoClass As String
        Public Property LienFlag As Boolean
        Public Property CreatedTs As DateTime
        Public Property DeductibleAmount As Decimal
        Public Property NetAmount As Decimal
        Public Property Quantity As Integer
        Public Property ContactEmail As String
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Transit cession reconciles for the quarter-end accrual.
    ''' </summary>
    Public Class TransitCessionRepository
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
        ''' Transit cession flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCessionNo(ByVal rec As TransitCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CessionNo) Then
                problems.Add("Cession no is required")
            ElseIf rec.CessionNo.Length > 12 Then
                problems.Add("Cession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cession screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cession reports on for the nightly close.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As TransitCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cession reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As TransitCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit cession recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As TransitCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1997, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cession re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As TransitCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cession posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As TransitCessionRepositoryRow) As List(Of String)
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
        ''' Transit cession re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As TransitCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cession reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As TransitCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cession recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitCessionRepositoryRow) As List(Of String)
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
        ''' Transit cession reverses when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitCessionByBroker(ByVal cessionNo As String) As List(Of TransitCessionRepositoryRow)
            Dim result As New List(Of TransitCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM dbo.TRANSIT_CESSION WHERE CESSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cessionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit cession validates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindTransitCessionByBroker2(ByVal lienFlag As Boolean) As List(Of TransitCessionRepositoryRow)
            Dim result As New List(Of TransitCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM dbo.TRANSIT_CESSION WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit cession posts once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit cession re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateTransitRef2(ByVal rec As TransitCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cession reconciles so finance can reconcile.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Transit cession reverses when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit cession approves for the quarter-end accrual.
        ''' </summary>
        Public Function FindTransitCessionByPeriod(ByVal contactEmail As String) As List(Of TransitCessionRepositoryRow)
            Dim result As New List(Of TransitCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM dbo.TRANSIT_CESSION WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit cession loads when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitCessionOpen(ByVal cargoClass As String) As List(Of TransitCessionRepositoryRow)
            Dim result As New List(Of TransitCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM dbo.TRANSIT_CESSION WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit cession allocates for the nightly close.
        ''' </summary>
        Public Function FindTransitCessionByKey(ByVal quantity As Integer) As List(Of TransitCessionRepositoryRow)
            Dim result As New List(Of TransitCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM dbo.TRANSIT_CESSION WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit cession allocates for the quarter-end accrual.
        ''' </summary>
        Public Function FindTransitCessionOpen2(ByVal quantity As Integer) As List(Of TransitCessionRepositoryRow)
            Dim result As New List(Of TransitCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM dbo.TRANSIT_CESSION WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit cession archives for the monthly bordereau.
        ''' </summary>
        Public Function FindTransitCessionOpen3(ByVal netAmount As Decimal) As List(Of TransitCessionRepositoryRow)
            Dim result As New List(Of TransitCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM dbo.TRANSIT_CESSION WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit cession re-rates for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit cession reverses for sanction screening.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As TransitCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cession reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTransitRef3(ByVal rec As TransitCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cession loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As TransitCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
