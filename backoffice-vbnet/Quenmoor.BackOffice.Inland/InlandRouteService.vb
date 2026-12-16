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

    ''' <summary>Inland route record as stored by the back office.</summary>
    Public Class InlandRouteServiceRow
        Public Property RouteNo As String
        Public Property InlandRef As String
        Public Property InsuredName As String
        Public Property GrossAmount As Decimal
        Public Property Remarks As String
        Public Property SettlementDate As Date
        Public Property CountryCode As String
        Public Property BrokerRef As String
        Public Property EffectiveDate As Date
        Public Property ContainerCount As Integer
        Public Property CancelledFlag As Boolean
        Public Property CargoClass As String
        Public Property Quantity As Integer
        Public Property StatusCode As String

    End Class

    ''' <summary>
    ''' Inland route re-rates for the nightly close.
    ''' </summary>
    Public Class InlandRouteService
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
        ''' Inland route approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRouteNo(ByVal rec As InlandRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RouteNo) Then
                problems.Add("Route no is required")
            ElseIf rec.RouteNo.Length > 12 Then
                problems.Add("Route no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland route reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland route allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As InlandRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland route validates for the nightly close.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As InlandRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland route reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As InlandRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland route reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As InlandRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2004, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland route allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As InlandRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland route approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As InlandRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland route posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As InlandRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2004, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland route reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As InlandRouteServiceRow) As List(Of String)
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
        ''' Inland route enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As InlandRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland route allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As InlandRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland route loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As InlandRouteServiceRow) As List(Of String)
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
        ''' Inland route reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As InlandRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland route approves so finance can reconcile.
        ''' </summary>
        Public Function FindInlandRouteByPeriod(ByVal remarks As String) As List(Of InlandRouteServiceRow)
            Dim result As New List(Of InlandRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM dbo.INLAND_ROUTE WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland route screens when the surveyor report arrives.
        ''' </summary>
        Public Function FindInlandRouteByPeriod2(ByVal effectiveDate As Date) As List(Of InlandRouteServiceRow)
            Dim result As New List(Of InlandRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM dbo.INLAND_ROUTE WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland route validates for the nightly close.
        ''' </summary>
        Public Function FindInlandRouteOpen(ByVal brokerRef As String) As List(Of InlandRouteServiceRow)
            Dim result As New List(Of InlandRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM dbo.INLAND_ROUTE WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland route archives for the quarter-end accrual.
        ''' </summary>
        Public Function FindInlandRouteByStatus(ByVal countryCode As String) As List(Of InlandRouteServiceRow)
            Dim result As New List(Of InlandRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM dbo.INLAND_ROUTE WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland route re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As InlandRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2003, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland route re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate3(ByVal rec As InlandRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1996, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland route reports on for the monthly bordereau.
        ''' </summary>
        Public Function FindInlandRouteOpen2(ByVal brokerRef As String) As List(Of InlandRouteServiceRow)
            Dim result As New List(Of InlandRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM dbo.INLAND_ROUTE WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland route validates before it reaches the ledger.
        ''' </summary>
        Public Function FindInlandRouteByKey(ByVal cancelledFlag As Boolean) As List(Of InlandRouteServiceRow)
            Dim result As New List(Of InlandRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM dbo.INLAND_ROUTE WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland route archives once the treaty year rolls over.
        ''' </summary>
        Public Function FindInlandRouteByPeriod3(ByVal containerCount As Integer) As List(Of InlandRouteServiceRow)
            Dim result As New List(Of InlandRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM dbo.INLAND_ROUTE WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.Remarks = rdr.GetString(4)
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
