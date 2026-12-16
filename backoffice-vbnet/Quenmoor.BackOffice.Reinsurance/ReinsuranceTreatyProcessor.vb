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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance treaty record as stored by the back office.</summary>
    Public Class ReinsuranceTreatyProcessorRow
        Public Property TreatyNo As String
        Public Property ReinsuranceRef As String
        Public Property CargoClass As String
        Public Property PerilCode As String
        Public Property SurveyorRef As String
        Public Property LineCount As Integer
        Public Property Remarks As String
        Public Property ContainerCount As Integer
        Public Property CurrencyCode As String
        Public Property RatePct As Decimal
        Public Property TaxAmount As Decimal

    End Class

    ''' <summary>
    ''' Reinsurance treaty reports on before it reaches the ledger.
    ''' </summary>
    Public Class ReinsuranceTreatyProcessor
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
        ''' Reinsurance treaty archives for sanction screening.
        ''' </summary>
        Private Function ValidateTreatyNo(ByVal rec As ReinsuranceTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyNo) Then
                problems.Add("Treaty no is required")
            ElseIf rec.TreatyNo.Length > 12 Then
                problems.Add("Treaty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance treaty flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 12 Then
                problems.Add("Reinsurance ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance treaty recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As ReinsuranceTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance treaty loads for the nightly close.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ReinsuranceTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance treaty flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ReinsuranceTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance treaty extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ReinsuranceTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance treaty reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ReinsuranceTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance treaty recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ReinsuranceTreatyProcessorRow) As List(Of String)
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
        ''' Reinsurance treaty posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ReinsuranceTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance treaty loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As ReinsuranceTreatyProcessorRow) As List(Of String)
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
        ''' Reinsurance treaty flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ReinsuranceTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance treaty re-rates for sanction screening.
        ''' </summary>
        Public Function FindReinsuranceTreatyByBroker(ByVal treatyNo As String) As List(Of ReinsuranceTreatyProcessorRow)
            Dim result As New List(Of ReinsuranceTreatyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, REINSURANCE_REF, CARGO_CLASS, PERIL_CODE, SURVEYOR_REF FROM dbo.REINSURANCE_TREATY WHERE TREATY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceTreatyProcessorRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance treaty flags when the vessel changes flag.
        ''' </summary>
        Public Function FindReinsuranceTreatyByBroker2(ByVal cargoClass As String) As List(Of ReinsuranceTreatyProcessorRow)
            Dim result As New List(Of ReinsuranceTreatyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, REINSURANCE_REF, CARGO_CLASS, PERIL_CODE, SURVEYOR_REF FROM dbo.REINSURANCE_TREATY WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceTreatyProcessorRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance treaty allocates for the claims handler queue.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance treaty validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As ReinsuranceTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance treaty allocates for sanction screening.
        ''' </summary>
        Public Function FindReinsuranceTreatyOpen(ByVal cargoClass As String) As List(Of ReinsuranceTreatyProcessorRow)
            Dim result As New List(Of ReinsuranceTreatyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, REINSURANCE_REF, CARGO_CLASS, PERIL_CODE, SURVEYOR_REF FROM dbo.REINSURANCE_TREATY WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceTreatyProcessorRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.SurveyorRef = rdr.GetString(4)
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
