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

Namespace Quenmoor.BackOffice.Storage

    ''' <summary>Emea storage referral record as stored by the back office.</summary>
    Public Class EmeaStorageReferralServiceRow
        Public Property ReferralNo As String
        Public Property StorageRef As String
        Public Property PortOfLoading As String
        Public Property PortOfDischarge As String
        Public Property CountryCode As String
        Public Property ContactEmail As String
        Public Property TreatyRef As String
        Public Property SumInsured As Decimal
        Public Property VoyageRef As String
        Public Property SettlementDate As Date
        Public Property Priority As Integer
        Public Property DeductibleAmount As Decimal
        Public Property InsuredName As String
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Emea storage referral loads for the monthly bordereau.
    ''' </summary>
    Public Class EmeaStorageReferralService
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
        ''' Emea storage referral reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReferralNo(ByVal rec As EmeaStorageReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReferralNo) Then
                problems.Add("Referral no is required")
            ElseIf rec.ReferralNo.Length > 12 Then
                problems.Add("Referral no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage referral validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As EmeaStorageReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 10 Then
                problems.Add("Storage ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage referral validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaStorageReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage referral enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaStorageReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage referral re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaStorageReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage referral enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaStorageReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage referral re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaStorageReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage referral allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaStorageReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage referral validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaStorageReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage referral extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaStorageReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2006, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage referral enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaStorageReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage referral reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaStorageReferralServiceRow) As List(Of String)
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
        ''' Emea storage referral enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaStorageReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage referral screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaStorageReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage referral recalculates for the nightly close.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea storage referral validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As EmeaStorageReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage referral reports on before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaStorageReferralOpen(ByVal countryCode As String) As List(Of EmeaStorageReferralServiceRow)
            Dim result As New List(Of EmeaStorageReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, STORAGE_REF, PORT_OF_LOADING, PORT_OF_DISCHARGE, COUNTRY_CODE FROM dbo.EMEA_STORAGE_REFERRAL WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStorageReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea storage referral screens for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As EmeaStorageReferralServiceRow) As List(Of String)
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
        ''' Emea storage referral flags ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaStorageReferralByKey(ByVal referralNo As String) As List(Of EmeaStorageReferralServiceRow)
            Dim result As New List(Of EmeaStorageReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, STORAGE_REF, PORT_OF_LOADING, PORT_OF_DISCHARGE, COUNTRY_CODE FROM dbo.EMEA_STORAGE_REFERRAL WHERE REFERRAL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", referralNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStorageReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea storage referral loads so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaStorageReferralByKey2(ByVal portOfDischarge As String) As List(Of EmeaStorageReferralServiceRow)
            Dim result As New List(Of EmeaStorageReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, STORAGE_REF, PORT_OF_LOADING, PORT_OF_DISCHARGE, COUNTRY_CODE FROM dbo.EMEA_STORAGE_REFERRAL WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStorageReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea storage referral allocates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea storage referral reverses for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaStorageReferralByBroker(ByVal treatyRef As String) As List(Of EmeaStorageReferralServiceRow)
            Dim result As New List(Of EmeaStorageReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, STORAGE_REF, PORT_OF_LOADING, PORT_OF_DISCHARGE, COUNTRY_CODE FROM dbo.EMEA_STORAGE_REFERRAL WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStorageReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea storage referral loads for the nightly close.
        ''' </summary>
        Public Function FindEmeaStorageReferralByKey3(ByVal deductibleAmount As Decimal) As List(Of EmeaStorageReferralServiceRow)
            Dim result As New List(Of EmeaStorageReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, STORAGE_REF, PORT_OF_LOADING, PORT_OF_DISCHARGE, COUNTRY_CODE FROM dbo.EMEA_STORAGE_REFERRAL WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStorageReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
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
