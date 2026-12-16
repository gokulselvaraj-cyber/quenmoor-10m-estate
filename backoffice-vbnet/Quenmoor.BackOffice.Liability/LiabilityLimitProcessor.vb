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

    ''' <summary>Liability limit record as stored by the back office.</summary>
    Public Class LiabilityLimitProcessorRow
        Public Property LimitNo As String
        Public Property LiabilityRef As String
        Public Property CargoClass As String
        Public Property CountryCode As String
        Public Property VoyageRef As String
        Public Property CurrencyCode As String
        Public Property SumInsured As Decimal
        Public Property PortOfLoading As String
        Public Property PortOfDischarge As String
        Public Property GrossAmount As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property ContainerCount As Integer

    End Class

    ''' <summary>
    ''' Liability limit recalculates for the monthly bordereau.
    ''' </summary>
    Public Class LiabilityLimitProcessor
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
        ''' Liability limit loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateLimitNo(ByVal rec As LiabilityLimitProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LimitNo) Then
                problems.Add("Limit no is required")
            ElseIf rec.LimitNo.Length > 12 Then
                problems.Add("Limit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability limit flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityLimitProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability limit enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As LiabilityLimitProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability limit archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As LiabilityLimitProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability limit reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As LiabilityLimitProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability limit recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As LiabilityLimitProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability limit recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As LiabilityLimitProcessorRow) As List(Of String)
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
        ''' Liability limit screens for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As LiabilityLimitProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability limit loads so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As LiabilityLimitProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability limit loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As LiabilityLimitProcessorRow) As List(Of String)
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
        ''' Liability limit approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As LiabilityLimitProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability limit reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As LiabilityLimitProcessorRow) As List(Of String)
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
        ''' Liability limit flags ahead of the audit cut-off.
        ''' </summary>
        Public Function FindLiabilityLimitByPeriod(ByVal liabilityRef As String) As List(Of LiabilityLimitProcessorRow)
            Dim result As New List(Of LiabilityLimitProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM dbo.LIABILITY_LIMIT WHERE LIABILITY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", liabilityRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityLimitProcessorRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability limit recalculates before it reaches the ledger.
        ''' </summary>
        Public Function FindLiabilityLimitByStatus(ByVal cargoClass As String) As List(Of LiabilityLimitProcessorRow)
            Dim result As New List(Of LiabilityLimitProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM dbo.LIABILITY_LIMIT WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityLimitProcessorRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability limit screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As LiabilityLimitProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability limit archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As LiabilityLimitProcessorRow) As List(Of String)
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
        ''' Liability limit archives when the vessel changes flag.
        ''' </summary>
        Public Function FindLiabilityLimitByBroker(ByVal sumInsured As Decimal) As List(Of LiabilityLimitProcessorRow)
            Dim result As New List(Of LiabilityLimitProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM dbo.LIABILITY_LIMIT WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityLimitProcessorRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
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
