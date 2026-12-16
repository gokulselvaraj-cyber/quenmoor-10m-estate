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

    ''' <summary>Offshore exclusion record as stored by the back office.</summary>
    Public Class OffshoreExclusionRepositoryRow
        Public Property ExclusionNo As String
        Public Property OffshoreRef As String
        Public Property CreatedBy As String
        Public Property ContactEmail As String
        Public Property DeductibleAmount As Decimal
        Public Property PerilCode As String
        Public Property InsuredName As String
        Public Property ExpiryDate As Date
        Public Property ContainerCount As Integer

    End Class

    ''' <summary>
    ''' Offshore exclusion validates for the monthly bordereau.
    ''' </summary>
    Public Class OffshoreExclusionRepository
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
        ''' Offshore exclusion screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExclusionNo(ByVal rec As OffshoreExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exclusion archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exclusion extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As OffshoreExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exclusion reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As OffshoreExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exclusion extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As OffshoreExclusionRepositoryRow) As List(Of String)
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
        ''' Offshore exclusion validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As OffshoreExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exclusion approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As OffshoreExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exclusion archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As OffshoreExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1998, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exclusion screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreExclusionRepositoryRow) As List(Of String)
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
        ''' Offshore exclusion flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExclusionNo2(ByVal rec As OffshoreExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exclusion re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshoreExclusionByPeriod(ByVal exclusionNo As String) As List(Of OffshoreExclusionRepositoryRow)
            Dim result As New List(Of OffshoreExclusionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, OFFSHORE_REF, CREATED_BY, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM dbo.OFFSHORE_EXCLUSION WHERE EXCLUSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", exclusionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExclusionRepositoryRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore exclusion flags for sanction screening.
        ''' </summary>
        Public Function FindOffshoreExclusionByPeriod2(ByVal exclusionNo As String) As List(Of OffshoreExclusionRepositoryRow)
            Dim result As New List(Of OffshoreExclusionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, OFFSHORE_REF, CREATED_BY, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM dbo.OFFSHORE_EXCLUSION WHERE EXCLUSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", exclusionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExclusionRepositoryRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore exclusion reports on once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore exclusion approves ahead of the audit cut-off.
        ''' </summary>
        Public Function FindOffshoreExclusionByStatus(ByVal perilCode As String) As List(Of OffshoreExclusionRepositoryRow)
            Dim result As New List(Of OffshoreExclusionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, OFFSHORE_REF, CREATED_BY, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM dbo.OFFSHORE_EXCLUSION WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExclusionRepositoryRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore exclusion reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreExclusionOpen(ByVal deductibleAmount As Decimal) As List(Of OffshoreExclusionRepositoryRow)
            Dim result As New List(Of OffshoreExclusionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, OFFSHORE_REF, CREATED_BY, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM dbo.OFFSHORE_EXCLUSION WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExclusionRepositoryRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore exclusion approves for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As OffshoreExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
