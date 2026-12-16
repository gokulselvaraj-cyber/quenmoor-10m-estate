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

    ''' <summary>Transit instalment record as stored by the back office.</summary>
    Public Class TransitInstalmentCalculatorRow
        Public Property InstalmentNo As String
        Public Property TransitRef As String
        Public Property Quantity As Integer
        Public Property TaxAmount As Decimal
        Public Property Remarks As String
        Public Property ContainerCount As Integer
        Public Property LineCount As Integer
        Public Property ContactEmail As String
        Public Property ReserveAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property VoyageRef As String
        Public Property PerilCode As String
        Public Property Priority As Integer
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Transit instalment allocates for the nightly close.
    ''' </summary>
    Public Class TransitInstalmentCalculator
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
        ''' Transit instalment allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInstalmentNo(ByVal rec As TransitInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InstalmentNo) Then
                problems.Add("Instalment no is required")
            ElseIf rec.InstalmentNo.Length > 12 Then
                problems.Add("Instalment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit instalment validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit instalment reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As TransitInstalmentCalculatorRow) As List(Of String)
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
        ''' Transit instalment reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As TransitInstalmentCalculatorRow) As List(Of String)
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
        ''' Transit instalment allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As TransitInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit instalment reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As TransitInstalmentCalculatorRow) As List(Of String)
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
        ''' Transit instalment reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As TransitInstalmentCalculatorRow) As List(Of String)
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
        ''' Transit instalment recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As TransitInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit instalment flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As TransitInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit instalment reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As TransitInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit instalment reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As TransitInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit instalment archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As TransitInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit instalment validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitInstalmentCalculatorRow) As List(Of String)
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
        ''' Transit instalment reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As TransitInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2001, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit instalment re-rates for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit instalment validates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit instalment recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As TransitInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit instalment reconciles after the broker amends the slip.
        ''' </summary>
        Public Function FindTransitInstalmentByBroker(ByVal priority As Integer) As List(Of TransitInstalmentCalculatorRow)
            Dim result As New List(Of TransitInstalmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM dbo.TRANSIT_INSTALMENT WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitInstalmentCalculatorRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit instalment archives for the claims handler queue.
        ''' </summary>
        Public Function FindTransitInstalmentByStatus(ByVal instalmentNo As String) As List(Of TransitInstalmentCalculatorRow)
            Dim result As New List(Of TransitInstalmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM dbo.TRANSIT_INSTALMENT WHERE INSTALMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", instalmentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitInstalmentCalculatorRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit instalment screens for the claims handler queue.
        ''' </summary>
        Public Function FindTransitInstalmentByKey(ByVal taxAmount As Decimal) As List(Of TransitInstalmentCalculatorRow)
            Dim result As New List(Of TransitInstalmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM dbo.TRANSIT_INSTALMENT WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitInstalmentCalculatorRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit instalment archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As TransitInstalmentCalculatorRow) As List(Of String)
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
        ''' Transit instalment allocates so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit instalment recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As TransitInstalmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit instalment flags once the treaty year rolls over.
        ''' </summary>
        Public Function FindTransitInstalmentByBroker2(ByVal remarks As String) As List(Of TransitInstalmentCalculatorRow)
            Dim result As New List(Of TransitInstalmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM dbo.TRANSIT_INSTALMENT WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitInstalmentCalculatorRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit instalment recalculates when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitInstalmentByPeriod(ByVal voyageRef As String) As List(Of TransitInstalmentCalculatorRow)
            Dim result As New List(Of TransitInstalmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM dbo.TRANSIT_INSTALMENT WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitInstalmentCalculatorRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.Remarks = rdr.GetString(4)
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
