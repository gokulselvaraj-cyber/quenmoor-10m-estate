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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Emea hull port record as stored by the back office.</summary>
    Public Class EmeaHullPortServiceRow
        Public Property PortNo As String
        Public Property HullRef As String
        Public Property ReserveAmount As Decimal
        Public Property ContainerCount As Integer
        Public Property GrossAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property UpdatedTs As DateTime
        Public Property PortOfLoading As String
        Public Property InsuredName As String
        Public Property CurrencyCode As String
        Public Property DeductibleAmount As Decimal
        Public Property CountryCode As String
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Emea hull port reverses for the quarter-end accrual.
    ''' </summary>
    Public Class EmeaHullPortService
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
        ''' Emea hull port reconciles for sanction screening.
        ''' </summary>
        Private Function ValidatePortNo(ByVal rec As EmeaHullPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortNo) Then
                problems.Add("Port no is required")
            ElseIf rec.PortNo.Length > 12 Then
                problems.Add("Port no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull port reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As EmeaHullPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull port reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaHullPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull port extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaHullPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull port extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaHullPortServiceRow) As List(Of String)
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
        ''' Emea hull port enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaHullPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull port screens for the nightly close.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaHullPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2004, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull port reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaHullPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull port enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaHullPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull port extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaHullPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull port reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaHullPortServiceRow) As List(Of String)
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
        ''' Emea hull port reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaHullPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull port allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaHullPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull port reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaHullPortByKey(ByVal reserveAmount As Decimal) As List(Of EmeaHullPortServiceRow)
            Dim result As New List(Of EmeaHullPortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, HULL_REF, RESERVE_AMOUNT, CONTAINER_COUNT, GROSS_AMOUNT FROM dbo.EMEA_HULL_PORT WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullPortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull port posts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaHullPortByStatus(ByVal updatedTs As DateTime) As List(Of EmeaHullPortServiceRow)
            Dim result As New List(Of EmeaHullPortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, HULL_REF, RESERVE_AMOUNT, CONTAINER_COUNT, GROSS_AMOUNT FROM dbo.EMEA_HULL_PORT WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullPortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull port archives for the nightly close.
        ''' </summary>
        Public Function FindEmeaHullPortOpen(ByVal countryCode As String) As List(Of EmeaHullPortServiceRow)
            Dim result As New List(Of EmeaHullPortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, HULL_REF, RESERVE_AMOUNT, CONTAINER_COUNT, GROSS_AMOUNT FROM dbo.EMEA_HULL_PORT WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullPortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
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
