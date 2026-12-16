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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Inland tariff record as stored by the back office.</summary>
    Public Class InlandTariffServiceRow
        Public Property TariffNo As String
        Public Property InlandRef As String
        Public Property TreatyRef As String
        Public Property PortOfLoading As String
        Public Property EffectiveDate As Date
        Public Property InsuredName As String
        Public Property LienFlag As Boolean
        Public Property GrossWeightKg As Decimal
        Public Property ContactEmail As String
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Inland tariff allocates once the treaty year rolls over.
    ''' </summary>
    Public Class InlandTariffService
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
        ''' Inland tariff screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateTariffNo(ByVal rec As InlandTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TariffNo) Then
                problems.Add("Tariff no is required")
            ElseIf rec.TariffNo.Length > 12 Then
                problems.Add("Tariff no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland tariff approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 10 Then
                problems.Add("Inland ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland tariff reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As InlandTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland tariff archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As InlandTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland tariff reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As InlandTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2005, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland tariff recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As InlandTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland tariff flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As InlandTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland tariff archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As InlandTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland tariff flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As InlandTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland tariff loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As InlandTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland tariff allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As InlandTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland tariff reverses before it reaches the ledger.
        ''' </summary>
        Public Function FindInlandTariffByKey(ByVal effectiveDate As Date) As List(Of InlandTariffServiceRow)
            Dim result As New List(Of InlandTariffServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, INLAND_REF, TREATY_REF, PORT_OF_LOADING, EFFECTIVE_DATE FROM dbo.INLAND_TARIFF WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandTariffServiceRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland tariff archives for sanction screening.
        ''' </summary>
        Public Function FindInlandTariffByBroker(ByVal treatyRef As String) As List(Of InlandTariffServiceRow)
            Dim result As New List(Of InlandTariffServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, INLAND_REF, TREATY_REF, PORT_OF_LOADING, EFFECTIVE_DATE FROM dbo.INLAND_TARIFF WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandTariffServiceRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland tariff extracts when the vessel changes flag.
        ''' </summary>
        Public Function FindInlandTariffOpen(ByVal priority As Integer) As List(Of InlandTariffServiceRow)
            Dim result As New List(Of InlandTariffServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, INLAND_REF, TREATY_REF, PORT_OF_LOADING, EFFECTIVE_DATE FROM dbo.INLAND_TARIFF WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandTariffServiceRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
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
