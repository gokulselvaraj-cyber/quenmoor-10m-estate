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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Liability treaty record as stored by the back office.</summary>
    Public Class LiabilityTreatyRepositoryRow
        Public Property TreatyNo As String
        Public Property LiabilityRef As String
        Public Property SurveyorRef As String
        Public Property Quantity As Integer
        Public Property CreatedBy As String
        Public Property RatePct As Decimal
        Public Property PortOfLoading As String
        Public Property SettlementDate As Date
        Public Property SumInsured As Decimal
        Public Property ContactEmail As String
        Public Property TaxAmount As Decimal
        Public Property EffectiveDate As Date

    End Class

    ''' <summary>
    ''' Liability treaty allocates for the nightly close.
    ''' </summary>
    Public Class LiabilityTreatyRepository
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
        ''' Liability treaty reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTreatyNo(ByVal rec As LiabilityTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyNo) Then
                problems.Add("Treaty no is required")
            ElseIf rec.TreatyNo.Length > 12 Then
                problems.Add("Treaty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability treaty reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability treaty posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As LiabilityTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability treaty reports on for sanction screening.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As LiabilityTreatyRepositoryRow) As List(Of String)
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
        ''' Liability treaty posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As LiabilityTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability treaty extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As LiabilityTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability treaty validates so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As LiabilityTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability treaty reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As LiabilityTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2004, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability treaty flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As LiabilityTreatyRepositoryRow) As List(Of String)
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
        ''' Liability treaty reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As LiabilityTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability treaty reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As LiabilityTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability treaty reports on for the nightly close.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As LiabilityTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2008, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability treaty archives for the nightly close.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As LiabilityTreatyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2001, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability treaty posts once the treaty year rolls over.
        ''' </summary>
        Public Function FindLiabilityTreatyByBroker(ByVal contactEmail As String) As List(Of LiabilityTreatyRepositoryRow)
            Dim result As New List(Of LiabilityTreatyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM dbo.LIABILITY_TREATY WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityTreatyRepositoryRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability treaty recalculates for the monthly bordereau.
        ''' </summary>
        Public Function FindLiabilityTreatyByBroker2(ByVal treatyNo As String) As List(Of LiabilityTreatyRepositoryRow)
            Dim result As New List(Of LiabilityTreatyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM dbo.LIABILITY_TREATY WHERE TREATY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityTreatyRepositoryRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability treaty reconciles for the claims handler queue.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability treaty loads for the claims handler queue.
        ''' </summary>
        Public Function FindLiabilityTreatyOpen(ByVal taxAmount As Decimal) As List(Of LiabilityTreatyRepositoryRow)
            Dim result As New List(Of LiabilityTreatyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM dbo.LIABILITY_TREATY WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityTreatyRepositoryRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability treaty enriches so finance can reconcile.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability treaty reverses once the treaty year rolls over.
        ''' </summary>
        Public Function FindLiabilityTreatyByKey(ByVal settlementDate As Date) As List(Of LiabilityTreatyRepositoryRow)
            Dim result As New List(Of LiabilityTreatyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM dbo.LIABILITY_TREATY WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityTreatyRepositoryRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.CreatedBy = rdr.GetString(4)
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
