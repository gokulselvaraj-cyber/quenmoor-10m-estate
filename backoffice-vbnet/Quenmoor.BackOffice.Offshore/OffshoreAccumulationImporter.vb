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

    ''' <summary>Offshore accumulation record as stored by the back office.</summary>
    Public Class OffshoreAccumulationImporterRow
        Public Property AccumulationNo As String
        Public Property OffshoreRef As String
        Public Property CargoClass As String
        Public Property SurveyorRef As String
        Public Property LienFlag As Boolean
        Public Property InsuredName As String
        Public Property StatusCode As String
        Public Property BrokerRef As String
        Public Property CurrencyCode As String

    End Class

    ''' <summary>
    ''' Offshore accumulation re-rates when the vessel changes flag.
    ''' </summary>
    Public Class OffshoreAccumulationImporter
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
        ''' Offshore accumulation posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateAccumulationNo(ByVal rec As OffshoreAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AccumulationNo) Then
                problems.Add("Accumulation no is required")
            ElseIf rec.AccumulationNo.Length > 12 Then
                problems.Add("Accumulation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore accumulation screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore accumulation enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As OffshoreAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore accumulation extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As OffshoreAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore accumulation archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As OffshoreAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore accumulation reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As OffshoreAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore accumulation archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As OffshoreAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore accumulation reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As OffshoreAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore accumulation approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As OffshoreAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore accumulation screens when the vessel changes flag.
        ''' </summary>
        Public Function FindOffshoreAccumulationByKey(ByVal accumulationNo As String) As List(Of OffshoreAccumulationImporterRow)
            Dim result As New List(Of OffshoreAccumulationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM dbo.OFFSHORE_ACCUMULATION WHERE ACCUMULATION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", accumulationNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreAccumulationImporterRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore accumulation reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function FindOffshoreAccumulationByKey2(ByVal accumulationNo As String) As List(Of OffshoreAccumulationImporterRow)
            Dim result As New List(Of OffshoreAccumulationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM dbo.OFFSHORE_ACCUMULATION WHERE ACCUMULATION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", accumulationNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreAccumulationImporterRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore accumulation validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As OffshoreAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore accumulation reconciles for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore accumulation re-rates so finance can reconcile.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore accumulation allocates so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Offshore accumulation extracts for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreAccumulationByKey3(ByVal brokerRef As String) As List(Of OffshoreAccumulationImporterRow)
            Dim result As New List(Of OffshoreAccumulationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM dbo.OFFSHORE_ACCUMULATION WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreAccumulationImporterRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore accumulation approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As OffshoreAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore accumulation enriches for the nightly close.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As OffshoreAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore accumulation loads for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag3(ByVal rec As OffshoreAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore accumulation approves when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreAccumulationByPeriod(ByVal insuredName As String) As List(Of OffshoreAccumulationImporterRow)
            Dim result As New List(Of OffshoreAccumulationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM dbo.OFFSHORE_ACCUMULATION WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreAccumulationImporterRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore accumulation archives for sanction screening.
        ''' </summary>
        Public Function FindOffshoreAccumulationByStatus(ByVal insuredName As String) As List(Of OffshoreAccumulationImporterRow)
            Dim result As New List(Of OffshoreAccumulationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM dbo.OFFSHORE_ACCUMULATION WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreAccumulationImporterRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore accumulation enriches for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreAccumulationByStatus2(ByVal brokerRef As String) As List(Of OffshoreAccumulationImporterRow)
            Dim result As New List(Of OffshoreAccumulationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM dbo.OFFSHORE_ACCUMULATION WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreAccumulationImporterRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore accumulation approves when the vessel changes flag.
        ''' </summary>
        Public Function FindOffshoreAccumulationByBroker(ByVal accumulationNo As String) As List(Of OffshoreAccumulationImporterRow)
            Dim result As New List(Of OffshoreAccumulationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM dbo.OFFSHORE_ACCUMULATION WHERE ACCUMULATION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", accumulationNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreAccumulationImporterRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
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
