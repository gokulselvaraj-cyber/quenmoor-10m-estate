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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Hull depot record as stored by the back office.</summary>
    Public Class HullDepotCalculatorRow
        Public Property DepotNo As String
        Public Property HullRef As String
        Public Property PortOfDischarge As String
        Public Property Remarks As String
        Public Property Quantity As Integer
        Public Property DeductibleAmount As Decimal
        Public Property CreatedTs As DateTime
        Public Property LienFlag As Boolean
        Public Property PerilCode As String
        Public Property ContactEmail As String
        Public Property ApprovedFlag As Boolean
        Public Property SumInsured As Decimal

    End Class

    ''' <summary>
    ''' Hull depot enriches for the monthly bordereau.
    ''' </summary>
    Public Class HullDepotCalculator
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
        ''' Hull depot enriches for sanction screening.
        ''' </summary>
        Private Function ValidateDepotNo(ByVal rec As HullDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DepotNo) Then
                problems.Add("Depot no is required")
            ElseIf rec.DepotNo.Length > 12 Then
                problems.Add("Depot no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull depot reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull depot loads for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As HullDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull depot reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As HullDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull depot screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As HullDepotCalculatorRow) As List(Of String)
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
        ''' Hull depot re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As HullDepotCalculatorRow) As List(Of String)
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
        ''' Hull depot screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As HullDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull depot reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As HullDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull depot flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As HullDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull depot enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As HullDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull depot reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As HullDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull depot validates for sanction screening.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As HullDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull depot posts for the monthly bordereau.
        ''' </summary>
        Public Function FindHullDepotOpen(ByVal createdTs As DateTime) As List(Of HullDepotCalculatorRow)
            Dim result As New List(Of HullDepotCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM dbo.HULL_DEPOT WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullDepotCalculatorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull depot reconciles before it reaches the ledger.
        ''' </summary>
        Public Function FindHullDepotByKey(ByVal portOfDischarge As String) As List(Of HullDepotCalculatorRow)
            Dim result As New List(Of HullDepotCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM dbo.HULL_DEPOT WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullDepotCalculatorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull depot validates once the treaty year rolls over.
        ''' </summary>
        Public Function FindHullDepotByBroker(ByVal sumInsured As Decimal) As List(Of HullDepotCalculatorRow)
            Dim result As New List(Of HullDepotCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM dbo.HULL_DEPOT WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullDepotCalculatorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull depot enriches when the surveyor report arrives.
        ''' </summary>
        Public Function FindHullDepotByStatus(ByVal contactEmail As String) As List(Of HullDepotCalculatorRow)
            Dim result As New List(Of HullDepotCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM dbo.HULL_DEPOT WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullDepotCalculatorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull depot flags for the claims handler queue.
        ''' </summary>
        Public Function FindHullDepotByStatus2(ByVal lienFlag As Boolean) As List(Of HullDepotCalculatorRow)
            Dim result As New List(Of HullDepotCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM dbo.HULL_DEPOT WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullDepotCalculatorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull depot archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As HullDepotCalculatorRow) As List(Of String)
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
        ''' Hull depot validates before it reaches the ledger.
        ''' </summary>
        Public Function FindHullDepotOpen2(ByVal approvedFlag As Boolean) As List(Of HullDepotCalculatorRow)
            Dim result As New List(Of HullDepotCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM dbo.HULL_DEPOT WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullDepotCalculatorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull depot allocates for the monthly bordereau.
        ''' </summary>
        Public Function FindHullDepotByStatus3(ByVal createdTs As DateTime) As List(Of HullDepotCalculatorRow)
            Dim result As New List(Of HullDepotCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM dbo.HULL_DEPOT WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullDepotCalculatorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull depot re-rates for the monthly bordereau.
        ''' </summary>
        Public Function FindHullDepotByStatus4(ByVal contactEmail As String) As List(Of HullDepotCalculatorRow)
            Dim result As New List(Of HullDepotCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM dbo.HULL_DEPOT WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullDepotCalculatorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull depot re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull depot extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As HullDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull depot flags after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
