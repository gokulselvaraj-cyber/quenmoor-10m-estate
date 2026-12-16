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

    ''' <summary>Offshore inspection record as stored by the back office.</summary>
    Public Class OffshoreInspectionServiceRow
        Public Property InspectionNo As String
        Public Property OffshoreRef As String
        Public Property StatusCode As String
        Public Property LineCount As Integer
        Public Property PortOfLoading As String
        Public Property CountryCode As String
        Public Property NetAmount As Decimal
        Public Property InsuredName As String
        Public Property CreatedTs As DateTime
        Public Property DeductibleAmount As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property Quantity As Integer
        Public Property PortOfDischarge As String

    End Class

    ''' <summary>
    ''' Offshore inspection flags so finance can reconcile.
    ''' </summary>
    Public Class OffshoreInspectionService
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
        ''' Offshore inspection reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInspectionNo(ByVal rec As OffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InspectionNo) Then
                problems.Add("Inspection no is required")
            ElseIf rec.InspectionNo.Length > 12 Then
                problems.Add("Inspection no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As OffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshoreInspectionServiceRow) As List(Of String)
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
        ''' Offshore inspection screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As OffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection extracts for the nightly close.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As OffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As OffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As OffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection archives for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As OffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2007, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As OffshoreInspectionServiceRow) As List(Of String)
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
        ''' Offshore inspection recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As OffshoreInspectionServiceRow) As List(Of String)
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
        ''' Offshore inspection loads so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As OffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateInspectionNo2(ByVal rec As OffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InspectionNo) Then
                problems.Add("Inspection no is required")
            ElseIf rec.InspectionNo.Length > 12 Then
                problems.Add("Inspection no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection validates so finance can reconcile.
        ''' </summary>
        Public Function FindOffshoreInspectionOpen(ByVal quantity As Integer) As List(Of OffshoreInspectionServiceRow)
            Dim result As New List(Of OffshoreInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, OFFSHORE_REF, STATUS_CODE, LINE_COUNT, PORT_OF_LOADING FROM dbo.OFFSHORE_INSPECTION WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore inspection loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As OffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2003, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection archives when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore inspection allocates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore inspection posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As OffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection reverses once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshoreInspectionByBroker(ByVal insuredName As String) As List(Of OffshoreInspectionServiceRow)
            Dim result As New List(Of OffshoreInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, OFFSHORE_REF, STATUS_CODE, LINE_COUNT, PORT_OF_LOADING FROM dbo.OFFSHORE_INSPECTION WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore inspection loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateOffshoreRef2(ByVal rec As OffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection enriches for sanction screening.
        ''' </summary>
        Public Function FindOffshoreInspectionByKey(ByVal countryCode As String) As List(Of OffshoreInspectionServiceRow)
            Dim result As New List(Of OffshoreInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, OFFSHORE_REF, STATUS_CODE, LINE_COUNT, PORT_OF_LOADING FROM dbo.OFFSHORE_INSPECTION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore inspection reverses for the nightly close.
        ''' </summary>
        Public Function FindOffshoreInspectionByKey2(ByVal portOfLoading As String) As List(Of OffshoreInspectionServiceRow)
            Dim result As New List(Of OffshoreInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, OFFSHORE_REF, STATUS_CODE, LINE_COUNT, PORT_OF_LOADING FROM dbo.OFFSHORE_INSPECTION WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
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
