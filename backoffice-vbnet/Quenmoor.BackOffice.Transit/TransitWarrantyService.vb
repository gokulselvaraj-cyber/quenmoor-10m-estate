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

    ''' <summary>Transit warranty record as stored by the back office.</summary>
    Public Class TransitWarrantyServiceRow
        Public Property WarrantyNo As String
        Public Property TransitRef As String
        Public Property TaxAmount As Decimal
        Public Property Quantity As Integer
        Public Property PortOfDischarge As String
        Public Property SumInsured As Decimal
        Public Property UpdatedTs As DateTime
        Public Property BrokerRef As String
        Public Property GrossAmount As Decimal
        Public Property LineCount As Integer
        Public Property StatusCode As String
        Public Property PerilCode As String

    End Class

    ''' <summary>
    ''' Transit warranty re-rates when the surveyor report arrives.
    ''' </summary>
    Public Class TransitWarrantyService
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
        ''' Transit warranty reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateWarrantyNo(ByVal rec As TransitWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.WarrantyNo) Then
                problems.Add("Warranty no is required")
            ElseIf rec.WarrantyNo.Length > 12 Then
                problems.Add("Warranty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit warranty extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit warranty enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As TransitWarrantyServiceRow) As List(Of String)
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
        ''' Transit warranty reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As TransitWarrantyServiceRow) As List(Of String)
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
        ''' Transit warranty reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As TransitWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit warranty validates for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As TransitWarrantyServiceRow) As List(Of String)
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
        ''' Transit warranty reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As TransitWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit warranty approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As TransitWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit warranty re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As TransitWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit warranty enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As TransitWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit warranty loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As TransitWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit warranty flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As TransitWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit warranty validates for the claims handler queue.
        ''' </summary>
        Public Function FindTransitWarrantyByBroker(ByVal taxAmount As Decimal) As List(Of TransitWarrantyServiceRow)
            Dim result As New List(Of TransitWarrantyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM dbo.TRANSIT_WARRANTY WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitWarrantyServiceRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit warranty posts after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Transit warranty loads for the quarter-end accrual.
        ''' </summary>
        Public Function FindTransitWarrantyByKey(ByVal statusCode As String) As List(Of TransitWarrantyServiceRow)
            Dim result As New List(Of TransitWarrantyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM dbo.TRANSIT_WARRANTY WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitWarrantyServiceRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit warranty approves ahead of the audit cut-off.
        ''' </summary>
        Public Function FindTransitWarrantyByPeriod(ByVal warrantyNo As String) As List(Of TransitWarrantyServiceRow)
            Dim result As New List(Of TransitWarrantyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM dbo.TRANSIT_WARRANTY WHERE WARRANTY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", warrantyNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitWarrantyServiceRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit warranty enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As TransitWarrantyServiceRow) As List(Of String)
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
        ''' Transit warranty extracts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindTransitWarrantyByStatus(ByVal updatedTs As DateTime) As List(Of TransitWarrantyServiceRow)
            Dim result As New List(Of TransitWarrantyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM dbo.TRANSIT_WARRANTY WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitWarrantyServiceRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit warranty reverses for the quarter-end accrual.
        ''' </summary>
        Public Function FindTransitWarrantyOpen(ByVal transitRef As String) As List(Of TransitWarrantyServiceRow)
            Dim result As New List(Of TransitWarrantyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM dbo.TRANSIT_WARRANTY WHERE TRANSIT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", transitRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitWarrantyServiceRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit warranty screens after the broker amends the slip.
        ''' </summary>
        Public Function FindTransitWarrantyByKey2(ByVal portOfDischarge As String) As List(Of TransitWarrantyServiceRow)
            Dim result As New List(Of TransitWarrantyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM dbo.TRANSIT_WARRANTY WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitWarrantyServiceRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit warranty extracts for the nightly close.
        ''' </summary>
        Public Function FindTransitWarrantyByKey3(ByVal warrantyNo As String) As List(Of TransitWarrantyServiceRow)
            Dim result As New List(Of TransitWarrantyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM dbo.TRANSIT_WARRANTY WHERE WARRANTY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", warrantyNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitWarrantyServiceRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit warranty validates once the treaty year rolls over.
        ''' </summary>
        Public Function FindTransitWarrantyByKey4(ByVal statusCode As String) As List(Of TransitWarrantyServiceRow)
            Dim result As New List(Of TransitWarrantyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM dbo.TRANSIT_WARRANTY WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitWarrantyServiceRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit warranty validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As TransitWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
