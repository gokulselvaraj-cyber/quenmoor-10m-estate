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

    ''' <summary>Storage salvage record as stored by the back office.</summary>
    Public Class StorageSalvageCalculatorRow
        Public Property SalvageNo As String
        Public Property StorageRef As String
        Public Property CargoClass As String
        Public Property DeductibleAmount As Decimal
        Public Property CurrencyCode As String
        Public Property SurveyorRef As String
        Public Property UpdatedTs As DateTime
        Public Property ContactEmail As String
        Public Property EffectiveDate As Date

    End Class

    ''' <summary>
    ''' Storage salvage enriches when the vessel changes flag.
    ''' </summary>
    Public Class StorageSalvageCalculator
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
        ''' Storage salvage reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSalvageNo(ByVal rec As StorageSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SalvageNo) Then
                problems.Add("Salvage no is required")
            ElseIf rec.SalvageNo.Length > 12 Then
                problems.Add("Salvage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage salvage loads for the nightly close.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage salvage loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As StorageSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage salvage enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As StorageSalvageCalculatorRow) As List(Of String)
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
        ''' Storage salvage approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As StorageSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage salvage reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As StorageSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage salvage enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As StorageSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage salvage allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As StorageSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage salvage screens for sanction screening.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As StorageSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1992, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage salvage validates for sanction screening.
        ''' </summary>
        Private Function ValidateStorageRef2(ByVal rec As StorageSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage salvage archives for the monthly bordereau.
        ''' </summary>
        Public Function FindStorageSalvageByKey(ByVal surveyorRef As String) As List(Of StorageSalvageCalculatorRow)
            Dim result As New List(Of StorageSalvageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM dbo.STORAGE_SALVAGE WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageSalvageCalculatorRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage salvage extracts for sanction screening.
        ''' </summary>
        Public Function FindStorageSalvageByKey2(ByVal contactEmail As String) As List(Of StorageSalvageCalculatorRow)
            Dim result As New List(Of StorageSalvageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM dbo.STORAGE_SALVAGE WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageSalvageCalculatorRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage salvage recalculates for the claims handler queue.
        ''' </summary>
        Public Function FindStorageSalvageOpen(ByVal contactEmail As String) As List(Of StorageSalvageCalculatorRow)
            Dim result As New List(Of StorageSalvageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM dbo.STORAGE_SALVAGE WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageSalvageCalculatorRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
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
