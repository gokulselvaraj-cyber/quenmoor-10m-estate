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

    ''' <summary>Offshore reserve record as stored by the back office.</summary>
    Public Class OffshoreReserveServiceRow
        Public Property ReserveNo As String
        Public Property OffshoreRef As String
        Public Property DeductibleAmount As Decimal
        Public Property RatePct As Decimal
        Public Property ContactEmail As String
        Public Property SurveyorRef As String
        Public Property Remarks As String
        Public Property Quantity As Integer
        Public Property CreatedTs As DateTime
        Public Property CargoClass As String
        Public Property BrokerRef As String
        Public Property VoyageRef As String

    End Class

    ''' <summary>
    ''' Offshore reserve archives for the monthly bordereau.
    ''' </summary>
    Public Class OffshoreReserveService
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
        ''' Offshore reserve loads for the nightly close.
        ''' </summary>
        Private Function ValidateReserveNo(ByVal rec As OffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReserveNo) Then
                problems.Add("Reserve no is required")
            ElseIf rec.ReserveNo.Length > 12 Then
                problems.Add("Reserve no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore reserve reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore reserve posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As OffshoreReserveServiceRow) As List(Of String)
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
        ''' Offshore reserve archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As OffshoreReserveServiceRow) As List(Of String)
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
        ''' Offshore reserve flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As OffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore reserve enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As OffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore reserve validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As OffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore reserve loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As OffshoreReserveServiceRow) As List(Of String)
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
        ''' Offshore reserve recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As OffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore reserve approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As OffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore reserve posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As OffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore reserve allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As OffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore reserve reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreReserveByStatus(ByVal cargoClass As String) As List(Of OffshoreReserveServiceRow)
            Dim result As New List(Of OffshoreReserveServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM dbo.OFFSHORE_RESERVE WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreReserveServiceRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore reserve posts for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore reserve reverses for the nightly close.
        ''' </summary>
        Public Function FindOffshoreReserveByStatus2(ByVal ratePct As Decimal) As List(Of OffshoreReserveServiceRow)
            Dim result As New List(Of OffshoreReserveServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM dbo.OFFSHORE_RESERVE WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreReserveServiceRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore reserve recalculates for the monthly bordereau.
        ''' </summary>
        Public Function FindOffshoreReserveByBroker(ByVal cargoClass As String) As List(Of OffshoreReserveServiceRow)
            Dim result As New List(Of OffshoreReserveServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM dbo.OFFSHORE_RESERVE WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreReserveServiceRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore reserve reconciles for sanction screening.
        ''' </summary>
        Public Function FindOffshoreReserveByStatus3(ByVal reserveNo As String) As List(Of OffshoreReserveServiceRow)
            Dim result As New List(Of OffshoreReserveServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM dbo.OFFSHORE_RESERVE WHERE RESERVE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreReserveServiceRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore reserve posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As OffshoreReserveServiceRow) As List(Of String)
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
        ''' Offshore reserve validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As OffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore reserve loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As OffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore reserve reverses after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Offshore reserve flags for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreReserveByKey(ByVal createdTs As DateTime) As List(Of OffshoreReserveServiceRow)
            Dim result As New List(Of OffshoreReserveServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM dbo.OFFSHORE_RESERVE WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreReserveServiceRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore reserve validates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
