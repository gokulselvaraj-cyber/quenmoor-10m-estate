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

    ''' <summary>Offshore exposure record as stored by the back office.</summary>
    Public Class OffshoreExposureImporterRow
        Public Property ExposureNo As String
        Public Property OffshoreRef As String
        Public Property SumInsured As Decimal
        Public Property PerilCode As String
        Public Property PortOfLoading As String
        Public Property Priority As Integer
        Public Property TaxAmount As Decimal
        Public Property ContactEmail As String
        Public Property CurrencyCode As String

    End Class

    ''' <summary>
    ''' Offshore exposure flags when the vessel changes flag.
    ''' </summary>
    Public Class OffshoreExposureImporter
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
        ''' Offshore exposure screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExposureNo(ByVal rec As OffshoreExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExposureNo) Then
                problems.Add("Exposure no is required")
            ElseIf rec.ExposureNo.Length > 12 Then
                problems.Add("Exposure no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exposure recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exposure approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As OffshoreExposureImporterRow) As List(Of String)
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
        ''' Offshore exposure approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As OffshoreExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exposure approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As OffshoreExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exposure posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As OffshoreExposureImporterRow) As List(Of String)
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
        ''' Offshore exposure approves for the nightly close.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As OffshoreExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exposure recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As OffshoreExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exposure reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As OffshoreExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore exposure reports on after the broker amends the slip.
        ''' </summary>
        Public Function FindOffshoreExposureByKey(ByVal currencyCode As String) As List(Of OffshoreExposureImporterRow)
            Dim result As New List(Of OffshoreExposureImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM dbo.OFFSHORE_EXPOSURE WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExposureImporterRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.PerilCode = rdr.GetString(3)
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
