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

    ''' <summary>Storage settlement record as stored by the back office.</summary>
    Public Class StorageSettlementImporterRow
        Public Property SettlementNo As String
        Public Property StorageRef As String
        Public Property CountryCode As String
        Public Property LineCount As Integer
        Public Property InsuredName As String
        Public Property VesselName As String
        Public Property ContainerCount As Integer
        Public Property TaxAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property CargoClass As String
        Public Property Quantity As Integer
        Public Property PortOfLoading As String
        Public Property DeductibleAmount As Decimal
        Public Property TreatyRef As String

    End Class

    ''' <summary>
    ''' Storage settlement loads so finance can reconcile.
    ''' </summary>
    Public Class StorageSettlementImporter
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
        ''' Storage settlement posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSettlementNo(ByVal rec As StorageSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SettlementNo) Then
                problems.Add("Settlement no is required")
            ElseIf rec.SettlementNo.Length > 12 Then
                problems.Add("Settlement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage settlement posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage settlement approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As StorageSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage settlement allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As StorageSettlementImporterRow) As List(Of String)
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
        ''' Storage settlement extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As StorageSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage settlement reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As StorageSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage settlement extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As StorageSettlementImporterRow) As List(Of String)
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
        ''' Storage settlement reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As StorageSettlementImporterRow) As List(Of String)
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
        ''' Storage settlement enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As StorageSettlementImporterRow) As List(Of String)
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
        ''' Storage settlement flags for sanction screening.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As StorageSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage settlement recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As StorageSettlementImporterRow) As List(Of String)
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
        ''' Storage settlement approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As StorageSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage settlement loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As StorageSettlementImporterRow) As List(Of String)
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
        ''' Storage settlement flags for the nightly close.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As StorageSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage settlement screens when the surveyor report arrives.
        ''' </summary>
        Public Function FindStorageSettlementByKey(ByVal treatyRef As String) As List(Of StorageSettlementImporterRow)
            Dim result As New List(Of StorageSettlementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, STORAGE_REF, COUNTRY_CODE, LINE_COUNT, INSURED_NAME FROM dbo.STORAGE_SETTLEMENT WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageSettlementImporterRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage settlement reverses for the nightly close.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As StorageSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage settlement reports on when the surveyor report arrives.
        ''' </summary>
        Public Function FindStorageSettlementByPeriod(ByVal lineCount As Integer) As List(Of StorageSettlementImporterRow)
            Dim result As New List(Of StorageSettlementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, STORAGE_REF, COUNTRY_CODE, LINE_COUNT, INSURED_NAME FROM dbo.STORAGE_SETTLEMENT WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageSettlementImporterRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage settlement validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementNo2(ByVal rec As StorageSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SettlementNo) Then
                problems.Add("Settlement no is required")
            ElseIf rec.SettlementNo.Length > 12 Then
                problems.Add("Settlement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage settlement reports on for the nightly close.
        ''' </summary>
        Public Function FindStorageSettlementOpen(ByVal storageRef As String) As List(Of StorageSettlementImporterRow)
            Dim result As New List(Of StorageSettlementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, STORAGE_REF, COUNTRY_CODE, LINE_COUNT, INSURED_NAME FROM dbo.STORAGE_SETTLEMENT WHERE STORAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", storageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageSettlementImporterRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage settlement loads for the claims handler queue.
        ''' </summary>
        Public Function FindStorageSettlementByStatus(ByVal vesselName As String) As List(Of StorageSettlementImporterRow)
            Dim result As New List(Of StorageSettlementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, STORAGE_REF, COUNTRY_CODE, LINE_COUNT, INSURED_NAME FROM dbo.STORAGE_SETTLEMENT WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageSettlementImporterRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage settlement posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity3(ByVal rec As StorageSettlementImporterRow) As List(Of String)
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
        ''' Storage settlement reverses for the monthly bordereau.
        ''' </summary>
        Public Function FindStorageSettlementOpen2(ByVal portOfLoading As String) As List(Of StorageSettlementImporterRow)
            Dim result As New List(Of StorageSettlementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, STORAGE_REF, COUNTRY_CODE, LINE_COUNT, INSURED_NAME FROM dbo.STORAGE_SETTLEMENT WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageSettlementImporterRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage settlement screens for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As StorageSettlementImporterRow) As List(Of String)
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
