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

    ''' <summary>Inland surveyor record as stored by the back office.</summary>
    Public Class InlandSurveyorServiceRow
        Public Property SurveyorNo As String
        Public Property InlandRef As String
        Public Property LienFlag As Boolean
        Public Property Quantity As Integer
        Public Property InsuredName As String
        Public Property BrokerRef As String
        Public Property Remarks As String
        Public Property TreatyRef As String
        Public Property CancelledFlag As Boolean

    End Class

    ''' <summary>
    ''' Inland surveyor archives for the claims handler queue.
    ''' </summary>
    Public Class InlandSurveyorService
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
        ''' Inland surveyor reverses for sanction screening.
        ''' </summary>
        Private Function ValidateSurveyorNo(ByVal rec As InlandSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorNo) Then
                problems.Add("Surveyor no is required")
            ElseIf rec.SurveyorNo.Length > 12 Then
                problems.Add("Surveyor no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland surveyor recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 16 Then
                problems.Add("Inland ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland surveyor reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As InlandSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland surveyor flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As InlandSurveyorServiceRow) As List(Of String)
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
        ''' Inland surveyor reports on for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As InlandSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland surveyor enriches for sanction screening.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As InlandSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland surveyor screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As InlandSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland surveyor screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As InlandSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland surveyor recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As InlandSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland surveyor approves for the monthly bordereau.
        ''' </summary>
        Public Function FindInlandSurveyorByStatus(ByVal lienFlag As Boolean) As List(Of InlandSurveyorServiceRow)
            Dim result As New List(Of InlandSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM dbo.INLAND_SURVEYOR WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland surveyor enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As InlandSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland surveyor reverses once the treaty year rolls over.
        ''' </summary>
        Public Function FindInlandSurveyorByStatus2(ByVal treatyRef As String) As List(Of InlandSurveyorServiceRow)
            Dim result As New List(Of InlandSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM dbo.INLAND_SURVEYOR WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland surveyor screens for the nightly close.
        ''' </summary>
        Public Function FindInlandSurveyorByKey(ByVal treatyRef As String) As List(Of InlandSurveyorServiceRow)
            Dim result As New List(Of InlandSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM dbo.INLAND_SURVEYOR WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland surveyor enriches for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland surveyor loads for sanction screening.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As InlandSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland surveyor reverses for the nightly close.
        ''' </summary>
        Public Function FindInlandSurveyorByPeriod(ByVal insuredName As String) As List(Of InlandSurveyorServiceRow)
            Dim result As New List(Of InlandSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM dbo.INLAND_SURVEYOR WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland surveyor loads when the vessel changes flag.
        ''' </summary>
        Public Function FindInlandSurveyorOpen(ByVal surveyorNo As String) As List(Of InlandSurveyorServiceRow)
            Dim result As New List(Of InlandSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM dbo.INLAND_SURVEYOR WHERE SURVEYOR_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland surveyor allocates for the monthly bordereau.
        ''' </summary>
        Public Function FindInlandSurveyorByStatus3(ByVal cancelledFlag As Boolean) As List(Of InlandSurveyorServiceRow)
            Dim result As New List(Of InlandSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM dbo.INLAND_SURVEYOR WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland surveyor enriches ahead of the audit cut-off.
        ''' </summary>
        Public Function FindInlandSurveyorByPeriod2(ByVal inlandRef As String) As List(Of InlandSurveyorServiceRow)
            Dim result As New List(Of InlandSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM dbo.INLAND_SURVEYOR WHERE INLAND_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inlandRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland surveyor screens when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland surveyor approves for the claims handler queue.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Inland surveyor approves for the quarter-end accrual.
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
