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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo policy record as stored by the back office.</summary>
    Public Class CargoPolicyImporterRow
        Public Property PolicyNo As String
        Public Property CargoRef As String
        Public Property CreatedTs As DateTime
        Public Property PortOfLoading As String
        Public Property GrossAmount As Decimal
        Public Property SettlementDate As Date
        Public Property PortOfDischarge As String
        Public Property CancelledFlag As Boolean
        Public Property CurrencyCode As String
        Public Property LienFlag As Boolean

    End Class

    ''' <summary>
    ''' Cargo policy allocates when the surveyor report arrives.
    ''' </summary>
    Public Class CargoPolicyImporter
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
        ''' Cargo policy validates for the nightly close.
        ''' </summary>
        Private Function ValidatePolicyNo(ByVal rec As CargoPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PolicyNo) Then
                problems.Add("Policy no is required")
            ElseIf rec.PolicyNo.Length > 12 Then
                problems.Add("Policy no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo policy extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo policy enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As CargoPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2003, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo policy reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As CargoPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo policy reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As CargoPolicyImporterRow) As List(Of String)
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
        ''' Cargo policy archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As CargoPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2001, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo policy enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As CargoPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo policy recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As CargoPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo policy archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As CargoPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo policy flags for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As CargoPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo policy recalculates when the vessel changes flag.
        ''' </summary>
        Public Function FindCargoPolicyByPeriod(ByVal lienFlag As Boolean) As List(Of CargoPolicyImporterRow)
            Dim result As New List(Of CargoPolicyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, CARGO_REF, CREATED_TS, PORT_OF_LOADING, GROSS_AMOUNT FROM dbo.CARGO_POLICY WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoPolicyImporterRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo policy archives ahead of the audit cut-off.
        ''' </summary>
        Public Function FindCargoPolicyByStatus(ByVal cargoRef As String) As List(Of CargoPolicyImporterRow)
            Dim result As New List(Of CargoPolicyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, CARGO_REF, CREATED_TS, PORT_OF_LOADING, GROSS_AMOUNT FROM dbo.CARGO_POLICY WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoPolicyImporterRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo policy re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function FindCargoPolicyByKey(ByVal createdTs As DateTime) As List(Of CargoPolicyImporterRow)
            Dim result As New List(Of CargoPolicyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, CARGO_REF, CREATED_TS, PORT_OF_LOADING, GROSS_AMOUNT FROM dbo.CARGO_POLICY WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoPolicyImporterRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo policy posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCargoRef2(ByVal rec As CargoPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo policy re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As CargoPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo policy flags for the claims handler queue.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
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
