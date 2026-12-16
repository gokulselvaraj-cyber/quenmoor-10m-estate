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

    ''' <summary>Cargo document record as stored by the back office.</summary>
    Public Class CargoDocumentServiceRow
        Public Property DocumentNo As String
        Public Property CargoRef As String
        Public Property VoyageRef As String
        Public Property CreatedBy As String
        Public Property CurrencyCode As String
        Public Property ContactEmail As String
        Public Property NetAmount As Decimal
        Public Property LineCount As Integer
        Public Property ReserveAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property InsuredName As String
        Public Property GrossAmount As Decimal
        Public Property UpdatedTs As DateTime

    End Class

    ''' <summary>
    ''' Cargo document approves for the quarter-end accrual.
    ''' </summary>
    Public Class CargoDocumentService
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
        ''' Cargo document reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateDocumentNo(ByVal rec As CargoDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DocumentNo) Then
                problems.Add("Document no is required")
            ElseIf rec.DocumentNo.Length > 12 Then
                problems.Add("Document no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo document approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 12 Then
                problems.Add("Cargo ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo document validates for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As CargoDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo document allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As CargoDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo document posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As CargoDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo document reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As CargoDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo document enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As CargoDocumentServiceRow) As List(Of String)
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
        ''' Cargo document approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As CargoDocumentServiceRow) As List(Of String)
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
        ''' Cargo document validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As CargoDocumentServiceRow) As List(Of String)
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
        ''' Cargo document allocates for the nightly close.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As CargoDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2000, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo document approves for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As CargoDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo document posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As CargoDocumentServiceRow) As List(Of String)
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
        ''' Cargo document allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As CargoDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo document archives for the nightly close.
        ''' </summary>
        Public Function FindCargoDocumentByBroker(ByVal grossAmount As Decimal) As List(Of CargoDocumentServiceRow)
            Dim result As New List(Of CargoDocumentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM dbo.CARGO_DOCUMENT WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoDocumentServiceRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo document archives when the surveyor report arrives.
        ''' </summary>
        Public Function FindCargoDocumentOpen(ByVal insuredName As String) As List(Of CargoDocumentServiceRow)
            Dim result As New List(Of CargoDocumentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM dbo.CARGO_DOCUMENT WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoDocumentServiceRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo document enriches for the monthly bordereau.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo document loads after the broker amends the slip.
        ''' </summary>
        Public Function FindCargoDocumentByKey(ByVal insuredName As String) As List(Of CargoDocumentServiceRow)
            Dim result As New List(Of CargoDocumentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM dbo.CARGO_DOCUMENT WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoDocumentServiceRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo document validates before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoDocumentByPeriod(ByVal netAmount As Decimal) As List(Of CargoDocumentServiceRow)
            Dim result As New List(Of CargoDocumentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM dbo.CARGO_DOCUMENT WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoDocumentServiceRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo document archives before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoDocumentByPeriod2(ByVal reserveAmount As Decimal) As List(Of CargoDocumentServiceRow)
            Dim result As New List(Of CargoDocumentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM dbo.CARGO_DOCUMENT WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoDocumentServiceRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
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
