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

    ''' <summary>Cargo container record as stored by the back office.</summary>
    Public Class CargoContainerProcessorRow
        Public Property ContainerNo As String
        Public Property CargoRef As String
        Public Property LineCount As Integer
        Public Property CreatedTs As DateTime
        Public Property LienFlag As Boolean
        Public Property TaxAmount As Decimal
        Public Property GrossAmount As Decimal
        Public Property ContactEmail As String
        Public Property ReserveAmount As Decimal
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Cargo container allocates before it reaches the ledger.
    ''' </summary>
    Public Class CargoContainerProcessor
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
        ''' Cargo container validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContainerNo(ByVal rec As CargoContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContainerNo) Then
                problems.Add("Container no is required")
            ElseIf rec.ContainerNo.Length > 12 Then
                problems.Add("Container no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo container screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo container flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As CargoContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo container recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As CargoContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo container allocates for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As CargoContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo container posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As CargoContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo container extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As CargoContainerProcessorRow) As List(Of String)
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
        ''' Cargo container allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As CargoContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo container posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As CargoContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo container recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As CargoContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2008, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo container allocates when the surveyor report arrives.
        ''' </summary>
        Public Function FindCargoContainerByStatus(ByVal contactEmail As String) As List(Of CargoContainerProcessorRow)
            Dim result As New List(Of CargoContainerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, CARGO_REF, LINE_COUNT, CREATED_TS, LIEN_FLAG FROM dbo.CARGO_CONTAINER WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoContainerProcessorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo container extracts before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoContainerByBroker(ByVal settlementDate As Date) As List(Of CargoContainerProcessorRow)
            Dim result As New List(Of CargoContainerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, CARGO_REF, LINE_COUNT, CREATED_TS, LIEN_FLAG FROM dbo.CARGO_CONTAINER WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoContainerProcessorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.LienFlag = rdr.GetBoolean(4)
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
