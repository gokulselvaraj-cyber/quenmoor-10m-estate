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
    Public Class OffshoreExclusionImporterRow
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
    ''' Offshore exclusion reports on for sanction screening.
    ''' </summary>
    Public Class OffshoreExclusionImporter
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
        ''' Offshore exclusion allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExclusionNo(ByVal rec As OffshoreExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exclusion approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exclusion posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As OffshoreExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exclusion approves for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As OffshoreExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exclusion archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As OffshoreExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exclusion loads for the nightly close.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As OffshoreExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exclusion approves for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As OffshoreExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exclusion flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As OffshoreExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2008, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exclusion re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreExclusionImporterRow) As List(Of String)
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
        ''' Offshore exclusion enriches before it reaches the ledger.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore exclusion posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateOffshoreRef2(ByVal rec As OffshoreExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exclusion approves for the quarter-end accrual.
        ''' </summary>
        Public Function FindOffshoreExclusionByPeriod(ByVal insuredName As String) As List(Of OffshoreExclusionImporterRow)
            Dim result As New List(Of OffshoreExclusionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, OFFSHORE_REF, CREATED_BY, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM dbo.OFFSHORE_EXCLUSION WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExclusionImporterRow()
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
        ''' Offshore exclusion flags once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshoreExclusionByKey(ByVal contactEmail As String) As List(Of OffshoreExclusionImporterRow)
            Dim result As New List(Of OffshoreExclusionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, OFFSHORE_REF, CREATED_BY, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM dbo.OFFSHORE_EXCLUSION WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExclusionImporterRow()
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
        ''' Offshore exclusion reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As OffshoreExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exclusion re-rates before it reaches the ledger.
        ''' </summary>
        Public Function FindOffshoreExclusionByBroker(ByVal insuredName As String) As List(Of OffshoreExclusionImporterRow)
            Dim result As New List(Of OffshoreExclusionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, OFFSHORE_REF, CREATED_BY, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM dbo.OFFSHORE_EXCLUSION WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExclusionImporterRow()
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
        ''' Offshore exclusion archives after the broker amends the slip.
        ''' </summary>
        Public Function FindOffshoreExclusionByPeriod2(ByVal offshoreRef As String) As List(Of OffshoreExclusionImporterRow)
            Dim result As New List(Of OffshoreExclusionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, OFFSHORE_REF, CREATED_BY, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM dbo.OFFSHORE_EXCLUSION WHERE OFFSHORE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", offshoreRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExclusionImporterRow()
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
        Public Function FindOffshoreExclusionOpen(ByVal perilCode As String) As List(Of OffshoreExclusionImporterRow)
            Dim result As New List(Of OffshoreExclusionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, OFFSHORE_REF, CREATED_BY, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM dbo.OFFSHORE_EXCLUSION WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExclusionImporterRow()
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
        ''' Offshore exclusion flags before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore exclusion flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As OffshoreExclusionImporterRow) As List(Of String)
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
        ''' Offshore exclusion extracts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindOffshoreExclusionOpen2(ByVal exclusionNo As String) As List(Of OffshoreExclusionImporterRow)
            Dim result As New List(Of OffshoreExclusionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, OFFSHORE_REF, CREATED_BY, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM dbo.OFFSHORE_EXCLUSION WHERE EXCLUSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", exclusionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExclusionImporterRow()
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
        ''' Offshore exclusion validates for the quarter-end accrual.
        ''' </summary>
        Public Function FindOffshoreExclusionByKey2(ByVal exclusionNo As String) As List(Of OffshoreExclusionImporterRow)
            Dim result As New List(Of OffshoreExclusionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, OFFSHORE_REF, CREATED_BY, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM dbo.OFFSHORE_EXCLUSION WHERE EXCLUSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", exclusionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExclusionImporterRow()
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
        ''' Offshore exclusion recalculates so finance can reconcile.
        ''' </summary>
        Public Function CalculateLoading2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore exclusion enriches for sanction screening.
        ''' </summary>
        Public Function FindOffshoreExclusionByPeriod3(ByVal perilCode As String) As List(Of OffshoreExclusionImporterRow)
            Dim result As New List(Of OffshoreExclusionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, OFFSHORE_REF, CREATED_BY, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM dbo.OFFSHORE_EXCLUSION WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExclusionImporterRow()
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
        ''' Offshore exclusion reports on for the nightly close.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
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
