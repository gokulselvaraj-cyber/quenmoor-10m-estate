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

    ''' <summary>Offshore insured record as stored by the back office.</summary>
    Public Class OffshoreInsuredProcessorRow
        Public Property InsuredNo As String
        Public Property OffshoreRef As String
        Public Property SumInsured As Decimal
        Public Property ContainerCount As Integer
        Public Property ContactEmail As String
        Public Property ReserveAmount As Decimal
        Public Property CountryCode As String
        Public Property ApprovedFlag As Boolean
        Public Property CargoClass As String
        Public Property EffectiveDate As Date
        Public Property CreatedBy As String
        Public Property Quantity As Integer

    End Class

    ''' <summary>
    ''' Offshore insured screens when the vessel changes flag.
    ''' </summary>
    Public Class OffshoreInsuredProcessor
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
        ''' Offshore insured re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredNo(ByVal rec As OffshoreInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredNo) Then
                problems.Add("Insured no is required")
            ElseIf rec.InsuredNo.Length > 12 Then
                problems.Add("Insured no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As OffshoreInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreInsuredProcessorRow) As List(Of String)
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
        ''' Offshore insured reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As OffshoreInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As OffshoreInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshoreInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As OffshoreInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As OffshoreInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2006, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As OffshoreInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured flags for the nightly close.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As OffshoreInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured posts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindOffshoreInsuredByPeriod(ByVal approvedFlag As Boolean) As List(Of OffshoreInsuredProcessorRow)
            Dim result As New List(Of OffshoreInsuredProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM dbo.OFFSHORE_INSURED WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreInsuredProcessorRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore insured reconciles before it reaches the ledger.
        ''' </summary>
        Public Function FindOffshoreInsuredByPeriod2(ByVal reserveAmount As Decimal) As List(Of OffshoreInsuredProcessorRow)
            Dim result As New List(Of OffshoreInsuredProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM dbo.OFFSHORE_INSURED WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreInsuredProcessorRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore insured extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As OffshoreInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2003, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured allocates for sanction screening.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As OffshoreInsuredProcessorRow) As List(Of String)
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
        ''' Offshore insured extracts for the quarter-end accrual.
        ''' </summary>
        Public Function FindOffshoreInsuredByStatus(ByVal reserveAmount As Decimal) As List(Of OffshoreInsuredProcessorRow)
            Dim result As New List(Of OffshoreInsuredProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM dbo.OFFSHORE_INSURED WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreInsuredProcessorRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore insured enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As OffshoreInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As OffshoreInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured reverses after the broker amends the slip.
        ''' </summary>
        Public Function FindOffshoreInsuredByKey(ByVal reserveAmount As Decimal) As List(Of OffshoreInsuredProcessorRow)
            Dim result As New List(Of OffshoreInsuredProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM dbo.OFFSHORE_INSURED WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreInsuredProcessorRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.ContactEmail = rdr.GetString(4)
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
