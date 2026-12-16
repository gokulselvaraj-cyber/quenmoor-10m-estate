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
    Public Class OffshoreInsuredServiceRow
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
    ''' Offshore insured re-rates for the monthly bordereau.
    ''' </summary>
    Public Class OffshoreInsuredService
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
        ''' Offshore insured allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredNo(ByVal rec As OffshoreInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredNo) Then
                problems.Add("Insured no is required")
            ElseIf rec.InsuredNo.Length > 12 Then
                problems.Add("Insured no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured loads for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As OffshoreInsuredServiceRow) As List(Of String)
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
        ''' Offshore insured reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As OffshoreInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreInsuredServiceRow) As List(Of String)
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
        ''' Offshore insured enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As OffshoreInsuredServiceRow) As List(Of String)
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
        Private Function ValidateApprovedFlag(ByVal rec As OffshoreInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As OffshoreInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As OffshoreInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1995, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As OffshoreInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore insured approves for the nightly close.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As OffshoreInsuredServiceRow) As List(Of String)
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
        ''' Offshore insured reports on once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshoreInsuredByPeriod(ByVal countryCode As String) As List(Of OffshoreInsuredServiceRow)
            Dim result As New List(Of OffshoreInsuredServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM dbo.OFFSHORE_INSURED WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreInsuredServiceRow()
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
        ''' Offshore insured re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateOffshoreRef2(ByVal rec As OffshoreInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
