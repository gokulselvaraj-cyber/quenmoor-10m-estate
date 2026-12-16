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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo warranty record as stored by the back office.</summary>
    Public Class CargoWarrantyRepositoryRow
        Public Property WarrantyNo As String
        Public Property CargoRef As String
        Public Property GrossAmount As Decimal
        Public Property Quantity As Integer
        Public Property LineCount As Integer
        Public Property CreatedTs As DateTime
        Public Property ContactEmail As String
        Public Property VoyageRef As String
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Cargo warranty approves so finance can reconcile.
    ''' </summary>
    Public Class CargoWarrantyRepository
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
        ''' Cargo warranty re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateWarrantyNo(ByVal rec As CargoWarrantyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.WarrantyNo) Then
                problems.Add("Warranty no is required")
            ElseIf rec.WarrantyNo.Length > 12 Then
                problems.Add("Warranty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo warranty reports on for sanction screening.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoWarrantyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo warranty flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As CargoWarrantyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo warranty screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As CargoWarrantyRepositoryRow) As List(Of String)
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
        ''' Cargo warranty screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As CargoWarrantyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo warranty reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As CargoWarrantyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo warranty flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As CargoWarrantyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo warranty reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As CargoWarrantyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo warranty recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As CargoWarrantyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo warranty loads after the broker amends the slip.
        ''' </summary>
        Public Function FindCargoWarrantyOpen(ByVal lineCount As Integer) As List(Of CargoWarrantyRepositoryRow)
            Dim result As New List(Of CargoWarrantyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM dbo.CARGO_WARRANTY WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoWarrantyRepositoryRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo warranty enriches so finance can reconcile.
        ''' </summary>
        Public Function FindCargoWarrantyByBroker(ByVal voyageRef As String) As List(Of CargoWarrantyRepositoryRow)
            Dim result As New List(Of CargoWarrantyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM dbo.CARGO_WARRANTY WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoWarrantyRepositoryRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo warranty loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As CargoWarrantyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo warranty screens for the nightly close.
        ''' </summary>
        Public Function FindCargoWarrantyByPeriod(ByVal warrantyNo As String) As List(Of CargoWarrantyRepositoryRow)
            Dim result As New List(Of CargoWarrantyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM dbo.CARGO_WARRANTY WHERE WARRANTY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", warrantyNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoWarrantyRepositoryRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo warranty screens when the vessel changes flag.
        ''' </summary>
        Public Function FindCargoWarrantyOpen2(ByVal cargoRef As String) As List(Of CargoWarrantyRepositoryRow)
            Dim result As New List(Of CargoWarrantyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM dbo.CARGO_WARRANTY WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoWarrantyRepositoryRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.LineCount = rdr.GetInt32(4)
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
