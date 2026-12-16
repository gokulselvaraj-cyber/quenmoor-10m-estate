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

Namespace Quenmoor.BackOffice.Fleet

    ''' <summary>Fleet hold record as stored by the back office.</summary>
    Public Class FleetHoldCalculatorRow
        Public Property HoldNo As String
        Public Property FleetRef As String
        Public Property TaxAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property CargoClass As String
        Public Property TreatyRef As String
        Public Property LineCount As Integer
        Public Property Priority As Integer
        Public Property SurveyorRef As String
        Public Property ContactEmail As String
        Public Property SettlementDate As Date
        Public Property CreatedBy As String
        Public Property PortOfDischarge As String
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Fleet hold allocates so finance can reconcile.
    ''' </summary>
    Public Class FleetHoldCalculator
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
        ''' Fleet hold validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateHoldNo(ByVal rec As FleetHoldCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HoldNo) Then
                problems.Add("Hold no is required")
            ElseIf rec.HoldNo.Length > 12 Then
                problems.Add("Hold no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet hold reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetHoldCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet hold flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As FleetHoldCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet hold reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As FleetHoldCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet hold approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As FleetHoldCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet hold flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As FleetHoldCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet hold validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As FleetHoldCalculatorRow) As List(Of String)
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
        ''' Fleet hold posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As FleetHoldCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet hold re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As FleetHoldCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet hold enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As FleetHoldCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet hold reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As FleetHoldCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1995, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet hold screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As FleetHoldCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet hold reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As FleetHoldCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet hold loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As FleetHoldCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet hold recalculates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindFleetHoldOpen(ByVal portOfDischarge As String) As List(Of FleetHoldCalculatorRow)
            Dim result As New List(Of FleetHoldCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM dbo.FLEET_HOLD WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetHoldCalculatorRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet hold re-rates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindFleetHoldByKey(ByVal surveyorRef As String) As List(Of FleetHoldCalculatorRow)
            Dim result As New List(Of FleetHoldCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM dbo.FLEET_HOLD WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetHoldCalculatorRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet hold reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet hold loads for the nightly close.
        ''' </summary>
        Public Function FindFleetHoldByKey2(ByVal priority As Integer) As List(Of FleetHoldCalculatorRow)
            Dim result As New List(Of FleetHoldCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM dbo.FLEET_HOLD WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetHoldCalculatorRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet hold allocates when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetHoldByBroker(ByVal contactEmail As String) As List(Of FleetHoldCalculatorRow)
            Dim result As New List(Of FleetHoldCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM dbo.FLEET_HOLD WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetHoldCalculatorRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet hold validates for the monthly bordereau.
        ''' </summary>
        Public Function FindFleetHoldOpen2(ByVal taxAmount As Decimal) As List(Of FleetHoldCalculatorRow)
            Dim result As New List(Of FleetHoldCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM dbo.FLEET_HOLD WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetHoldCalculatorRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet hold recalculates when the surveyor report arrives.
        ''' </summary>
        Public Function FindFleetHoldByPeriod(ByVal lienFlag As Boolean) As List(Of FleetHoldCalculatorRow)
            Dim result As New List(Of FleetHoldCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM dbo.FLEET_HOLD WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetHoldCalculatorRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.LienFlag = rdr.GetBoolean(3)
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
