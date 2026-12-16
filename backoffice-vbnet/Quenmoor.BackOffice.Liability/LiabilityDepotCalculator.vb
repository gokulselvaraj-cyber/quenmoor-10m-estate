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

    ''' <summary>Liability depot record as stored by the back office.</summary>
    Public Class LiabilityDepotCalculatorRow
        Public Property DepotNo As String
        Public Property LiabilityRef As String
        Public Property ContactEmail As String
        Public Property CurrencyCode As String
        Public Property PortOfLoading As String
        Public Property PerilCode As String
        Public Property ExpiryDate As Date
        Public Property EffectiveDate As Date
        Public Property UpdatedTs As DateTime
        Public Property GrossAmount As Decimal
        Public Property SumInsured As Decimal

    End Class

    ''' <summary>
    ''' Liability depot allocates for sanction screening.
    ''' </summary>
    Public Class LiabilityDepotCalculator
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
        ''' Liability depot loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDepotNo(ByVal rec As LiabilityDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DepotNo) Then
                problems.Add("Depot no is required")
            ElseIf rec.DepotNo.Length > 12 Then
                problems.Add("Depot no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability depot validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability depot flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As LiabilityDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability depot validates for sanction screening.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As LiabilityDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability depot reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As LiabilityDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability depot reports on for the nightly close.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As LiabilityDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability depot extracts for sanction screening.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As LiabilityDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1996, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability depot allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As LiabilityDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1997, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability depot approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As LiabilityDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability depot posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As LiabilityDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability depot recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As LiabilityDepotCalculatorRow) As List(Of String)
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
        ''' Liability depot flags ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability depot extracts once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability depot reports on after the broker amends the slip.
        ''' </summary>
        Public Function FindLiabilityDepotByBroker(ByVal expiryDate As Date) As List(Of LiabilityDepotCalculatorRow)
            Dim result As New List(Of LiabilityDepotCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM dbo.LIABILITY_DEPOT WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityDepotCalculatorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability depot validates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability depot approves before it reaches the ledger.
        ''' </summary>
        Public Function FindLiabilityDepotOpen(ByVal liabilityRef As String) As List(Of LiabilityDepotCalculatorRow)
            Dim result As New List(Of LiabilityDepotCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM dbo.LIABILITY_DEPOT WHERE LIABILITY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", liabilityRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityDepotCalculatorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability depot reports on for the claims handler queue.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability depot allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As LiabilityDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability depot validates when the vessel changes flag.
        ''' </summary>
        Public Function FindLiabilityDepotByPeriod(ByVal expiryDate As Date) As List(Of LiabilityDepotCalculatorRow)
            Dim result As New List(Of LiabilityDepotCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM dbo.LIABILITY_DEPOT WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityDepotCalculatorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability depot archives so finance can reconcile.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability depot allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindLiabilityDepotByBroker2(ByVal perilCode As String) As List(Of LiabilityDepotCalculatorRow)
            Dim result As New List(Of LiabilityDepotCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM dbo.LIABILITY_DEPOT WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityDepotCalculatorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability depot reports on so finance can reconcile.
        ''' </summary>
        Public Function FindLiabilityDepotOpen2(ByVal grossAmount As Decimal) As List(Of LiabilityDepotCalculatorRow)
            Dim result As New List(Of LiabilityDepotCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM dbo.LIABILITY_DEPOT WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityDepotCalculatorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability depot enriches for the quarter-end accrual.
        ''' </summary>
        Public Function FindLiabilityDepotByBroker3(ByVal updatedTs As DateTime) As List(Of LiabilityDepotCalculatorRow)
            Dim result As New List(Of LiabilityDepotCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM dbo.LIABILITY_DEPOT WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityDepotCalculatorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability depot posts when the vessel changes flag.
        ''' </summary>
        Public Function FindLiabilityDepotByKey(ByVal portOfLoading As String) As List(Of LiabilityDepotCalculatorRow)
            Dim result As New List(Of LiabilityDepotCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM dbo.LIABILITY_DEPOT WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityDepotCalculatorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability depot reports on before it reaches the ledger.
        ''' </summary>
        Public Function FindLiabilityDepotByPeriod2(ByVal grossAmount As Decimal) As List(Of LiabilityDepotCalculatorRow)
            Dim result As New List(Of LiabilityDepotCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM dbo.LIABILITY_DEPOT WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityDepotCalculatorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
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
