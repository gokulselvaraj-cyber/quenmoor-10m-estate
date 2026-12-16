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

    ''' <summary>Cargo retrocession record as stored by the back office.</summary>
    Public Class CargoRetrocessionImporterRow
        Public Property RetrocessionNo As String
        Public Property CargoRef As String
        Public Property CountryCode As String
        Public Property BrokerRef As String
        Public Property PortOfDischarge As String
        Public Property LienFlag As Boolean
        Public Property CreatedBy As String
        Public Property CurrencyCode As String
        Public Property ExpiryDate As Date
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Cargo retrocession archives when the vessel changes flag.
    ''' </summary>
    Public Class CargoRetrocessionImporter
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
        ''' Cargo retrocession posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRetrocessionNo(ByVal rec As CargoRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RetrocessionNo) Then
                problems.Add("Retrocession no is required")
            ElseIf rec.RetrocessionNo.Length > 12 Then
                problems.Add("Retrocession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As CargoRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As CargoRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As CargoRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As CargoRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As CargoRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As CargoRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As CargoRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2008, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As CargoRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession loads ahead of the audit cut-off.
        ''' </summary>
        Public Function FindCargoRetrocessionByStatus(ByVal expiryDate As Date) As List(Of CargoRetrocessionImporterRow)
            Dim result As New List(Of CargoRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, CARGO_REF, COUNTRY_CODE, BROKER_REF, PORT_OF_DISCHARGE FROM dbo.CARGO_RETROCESSION WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo retrocession flags for the quarter-end accrual.
        ''' </summary>
        Public Function FindCargoRetrocessionByKey(ByVal createdBy As String) As List(Of CargoRetrocessionImporterRow)
            Dim result As New List(Of CargoRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, CARGO_REF, COUNTRY_CODE, BROKER_REF, PORT_OF_DISCHARGE FROM dbo.CARGO_RETROCESSION WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo retrocession recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function FindCargoRetrocessionByPeriod(ByVal retrocessionNo As String) As List(Of CargoRetrocessionImporterRow)
            Dim result As New List(Of CargoRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, CARGO_REF, COUNTRY_CODE, BROKER_REF, PORT_OF_DISCHARGE FROM dbo.CARGO_RETROCESSION WHERE RETROCESSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", retrocessionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo retrocession reverses so finance can reconcile.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo retrocession reconciles when the vessel changes flag.
        ''' </summary>
        Public Function FindCargoRetrocessionByStatus2(ByVal cargoClass As String) As List(Of CargoRetrocessionImporterRow)
            Dim result As New List(Of CargoRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, CARGO_REF, COUNTRY_CODE, BROKER_REF, PORT_OF_DISCHARGE FROM dbo.CARGO_RETROCESSION WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoRetrocessionImporterRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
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
