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

Namespace Quenmoor.BackOffice.Broker

    ''' <summary>Emea broker deductible record as stored by the back office.</summary>
    Public Class EmeaBrokerDeductibleServiceRow
        Public Property DeductibleNo As String
        Public Property BrokerRef As String
        Public Property Quantity As Integer
        Public Property PortOfLoading As String
        Public Property CancelledFlag As Boolean
        Public Property LienFlag As Boolean
        Public Property VoyageRef As String
        Public Property SurveyorRef As String
        Public Property ApprovedFlag As Boolean
        Public Property TaxAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea broker deductible extracts for sanction screening.
    ''' </summary>
    Public Class EmeaBrokerDeductibleService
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
        ''' Emea broker deductible reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleNo(ByVal rec As EmeaBrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DeductibleNo) Then
                problems.Add("Deductible no is required")
            ElseIf rec.DeductibleNo.Length > 12 Then
                problems.Add("Deductible no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker deductible flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaBrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 10 Then
                problems.Add("Broker ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker deductible extracts for the nightly close.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaBrokerDeductibleServiceRow) As List(Of String)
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
        ''' Emea broker deductible enriches for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaBrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker deductible flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaBrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker deductible screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaBrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker deductible re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaBrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker deductible enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaBrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker deductible recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaBrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker deductible flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaBrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker deductible flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As EmeaBrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker deductible reconciles for sanction screening.
        ''' </summary>
        Public Function FindEmeaBrokerDeductibleByStatus(ByVal cancelledFlag As Boolean) As List(Of EmeaBrokerDeductibleServiceRow)
            Dim result As New List(Of EmeaBrokerDeductibleServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, BROKER_REF, QUANTITY, PORT_OF_LOADING, CANCELLED_FLAG FROM dbo.EMEA_BROKER_DEDUCTIBLE WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerDeductibleServiceRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker deductible posts for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaBrokerDeductibleByStatus2(ByVal brokerRef As String) As List(Of EmeaBrokerDeductibleServiceRow)
            Dim result As New List(Of EmeaBrokerDeductibleServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, BROKER_REF, QUANTITY, PORT_OF_LOADING, CANCELLED_FLAG FROM dbo.EMEA_BROKER_DEDUCTIBLE WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerDeductibleServiceRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker deductible archives ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea broker deductible reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As EmeaBrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker deductible reports on once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea broker deductible archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDeductibleNo2(ByVal rec As EmeaBrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DeductibleNo) Then
                problems.Add("Deductible no is required")
            ElseIf rec.DeductibleNo.Length > 12 Then
                problems.Add("Deductible no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker deductible screens for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaBrokerDeductibleByPeriod(ByVal taxAmount As Decimal) As List(Of EmeaBrokerDeductibleServiceRow)
            Dim result As New List(Of EmeaBrokerDeductibleServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, BROKER_REF, QUANTITY, PORT_OF_LOADING, CANCELLED_FLAG FROM dbo.EMEA_BROKER_DEDUCTIBLE WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerDeductibleServiceRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker deductible validates for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As EmeaBrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
