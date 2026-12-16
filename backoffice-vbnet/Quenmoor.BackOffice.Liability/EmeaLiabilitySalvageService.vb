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

    ''' <summary>Emea liability salvage record as stored by the back office.</summary>
    Public Class EmeaLiabilitySalvageServiceRow
        Public Property SalvageNo As String
        Public Property LiabilityRef As String
        Public Property LineCount As Integer
        Public Property PerilCode As String
        Public Property ReserveAmount As Decimal
        Public Property Quantity As Integer
        Public Property SurveyorRef As String
        Public Property RatePct As Decimal
        Public Property LienFlag As Boolean
        Public Property ContainerCount As Integer
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Emea liability salvage reconciles before it reaches the ledger.
    ''' </summary>
    Public Class EmeaLiabilitySalvageService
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
        ''' Emea liability salvage reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSalvageNo(ByVal rec As EmeaLiabilitySalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SalvageNo) Then
                problems.Add("Salvage no is required")
            ElseIf rec.SalvageNo.Length > 12 Then
                problems.Add("Salvage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability salvage reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As EmeaLiabilitySalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability salvage posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaLiabilitySalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability salvage reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaLiabilitySalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability salvage flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaLiabilitySalvageServiceRow) As List(Of String)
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
        ''' Emea liability salvage enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaLiabilitySalvageServiceRow) As List(Of String)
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
        ''' Emea liability salvage re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaLiabilitySalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability salvage screens for sanction screening.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaLiabilitySalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability salvage recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaLiabilitySalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability salvage extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaLiabilitySalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability salvage enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaLiabilitySalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability salvage posts when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea liability salvage archives for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaLiabilitySalvageByBroker(ByVal liabilityRef As String) As List(Of EmeaLiabilitySalvageServiceRow)
            Dim result As New List(Of EmeaLiabilitySalvageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, LIABILITY_REF, LINE_COUNT, PERIL_CODE, RESERVE_AMOUNT FROM dbo.EMEA_LIABILITY_SALVAGE WHERE LIABILITY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", liabilityRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilitySalvageServiceRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability salvage screens when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaLiabilitySalvageByBroker2(ByVal salvageNo As String) As List(Of EmeaLiabilitySalvageServiceRow)
            Dim result As New List(Of EmeaLiabilitySalvageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, LIABILITY_REF, LINE_COUNT, PERIL_CODE, RESERVE_AMOUNT FROM dbo.EMEA_LIABILITY_SALVAGE WHERE SALVAGE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", salvageNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilitySalvageServiceRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability salvage reconciles so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaLiabilitySalvageOpen(ByVal containerCount As Integer) As List(Of EmeaLiabilitySalvageServiceRow)
            Dim result As New List(Of EmeaLiabilitySalvageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, LIABILITY_REF, LINE_COUNT, PERIL_CODE, RESERVE_AMOUNT FROM dbo.EMEA_LIABILITY_SALVAGE WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilitySalvageServiceRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability salvage validates when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaLiabilitySalvageByPeriod(ByVal quantity As Integer) As List(Of EmeaLiabilitySalvageServiceRow)
            Dim result As New List(Of EmeaLiabilitySalvageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, LIABILITY_REF, LINE_COUNT, PERIL_CODE, RESERVE_AMOUNT FROM dbo.EMEA_LIABILITY_SALVAGE WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilitySalvageServiceRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability salvage recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea liability salvage reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As EmeaLiabilitySalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability salvage posts when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaLiabilitySalvageByBroker3(ByVal containerCount As Integer) As List(Of EmeaLiabilitySalvageServiceRow)
            Dim result As New List(Of EmeaLiabilitySalvageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, LIABILITY_REF, LINE_COUNT, PERIL_CODE, RESERVE_AMOUNT FROM dbo.EMEA_LIABILITY_SALVAGE WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilitySalvageServiceRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability salvage reports on so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaLiabilitySalvageByBroker4(ByVal surveyorRef As String) As List(Of EmeaLiabilitySalvageServiceRow)
            Dim result As New List(Of EmeaLiabilitySalvageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, LIABILITY_REF, LINE_COUNT, PERIL_CODE, RESERVE_AMOUNT FROM dbo.EMEA_LIABILITY_SALVAGE WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilitySalvageServiceRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability salvage archives for the nightly close.
        ''' </summary>
        Public Function FindEmeaLiabilitySalvageByBroker5(ByVal ratePct As Decimal) As List(Of EmeaLiabilitySalvageServiceRow)
            Dim result As New List(Of EmeaLiabilitySalvageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, LIABILITY_REF, LINE_COUNT, PERIL_CODE, RESERVE_AMOUNT FROM dbo.EMEA_LIABILITY_SALVAGE WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilitySalvageServiceRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability salvage screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As EmeaLiabilitySalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
