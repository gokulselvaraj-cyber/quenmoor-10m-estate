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

    ''' <summary>Emea cargo document record as stored by the back office.</summary>
    Public Class EmeaCargoDocumentServiceRow
        Public Property DocumentNo As String
        Public Property CargoRef As String
        Public Property ContactEmail As String
        Public Property NetAmount As Decimal
        Public Property ContainerCount As Integer
        Public Property SumInsured As Decimal
        Public Property CreatedBy As String
        Public Property RatePct As Decimal
        Public Property CreatedTs As DateTime
        Public Property ExpiryDate As Date

    End Class

    ''' <summary>
    ''' Emea cargo document loads for the quarter-end accrual.
    ''' </summary>
    Public Class EmeaCargoDocumentService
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
        ''' Emea cargo document validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDocumentNo(ByVal rec As EmeaCargoDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DocumentNo) Then
                problems.Add("Document no is required")
            ElseIf rec.DocumentNo.Length > 12 Then
                problems.Add("Document no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo document reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As EmeaCargoDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 12 Then
                problems.Add("Cargo ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo document flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaCargoDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo document extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaCargoDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo document screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaCargoDocumentServiceRow) As List(Of String)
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
        ''' Emea cargo document extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaCargoDocumentServiceRow) As List(Of String)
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
        ''' Emea cargo document re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaCargoDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo document validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaCargoDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo document screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaCargoDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo document reverses for sanction screening.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaCargoDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1990, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo document recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As EmeaCargoDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2009, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo document screens so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaCargoDocumentOpen(ByVal documentNo As String) As List(Of EmeaCargoDocumentServiceRow)
            Dim result As New List(Of EmeaCargoDocumentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, CARGO_REF, CONTACT_EMAIL, NET_AMOUNT, CONTAINER_COUNT FROM dbo.EMEA_CARGO_DOCUMENT WHERE DOCUMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", documentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoDocumentServiceRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo document screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As EmeaCargoDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo document extracts for the claims handler queue.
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
        ''' Emea cargo document loads for the nightly close.
        ''' </summary>
        Public Function FindEmeaCargoDocumentByPeriod(ByVal documentNo As String) As List(Of EmeaCargoDocumentServiceRow)
            Dim result As New List(Of EmeaCargoDocumentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, CARGO_REF, CONTACT_EMAIL, NET_AMOUNT, CONTAINER_COUNT FROM dbo.EMEA_CARGO_DOCUMENT WHERE DOCUMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", documentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoDocumentServiceRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo document screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As EmeaCargoDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1992, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo document archives when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaCargoDocumentOpen2(ByVal documentNo As String) As List(Of EmeaCargoDocumentServiceRow)
            Dim result As New List(Of EmeaCargoDocumentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, CARGO_REF, CONTACT_EMAIL, NET_AMOUNT, CONTAINER_COUNT FROM dbo.EMEA_CARGO_DOCUMENT WHERE DOCUMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", documentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoDocumentServiceRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.ContainerCount = rdr.GetInt32(4)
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
