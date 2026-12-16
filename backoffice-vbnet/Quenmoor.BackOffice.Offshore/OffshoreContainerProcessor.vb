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

    ''' <summary>Offshore container record as stored by the back office.</summary>
    Public Class OffshoreContainerProcessorRow
        Public Property ContainerNo As String
        Public Property OffshoreRef As String
        Public Property ReserveAmount As Decimal
        Public Property StatusCode As String
        Public Property Remarks As String
        Public Property LienFlag As Boolean
        Public Property SettlementDate As Date
        Public Property ContactEmail As String
        Public Property VesselName As String
        Public Property ExpiryDate As Date
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Offshore container approves before it reaches the ledger.
    ''' </summary>
    Public Class OffshoreContainerProcessor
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
        ''' Offshore container validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContainerNo(ByVal rec As OffshoreContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContainerNo) Then
                problems.Add("Container no is required")
            ElseIf rec.ContainerNo.Length > 12 Then
                problems.Add("Container no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore container recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore container screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreContainerProcessorRow) As List(Of String)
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
        ''' Offshore container flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As OffshoreContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore container archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As OffshoreContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore container extracts for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As OffshoreContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore container approves for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As OffshoreContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1999, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore container re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As OffshoreContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore container allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As OffshoreContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore container re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As OffshoreContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1996, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore container enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As OffshoreContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore container reports on before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore container reverses so finance can reconcile.
        ''' </summary>
        Public Function FindOffshoreContainerByStatus(ByVal remarks As String) As List(Of OffshoreContainerProcessorRow)
            Dim result As New List(Of OffshoreContainerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, OFFSHORE_REF, RESERVE_AMOUNT, STATUS_CODE, REMARKS FROM dbo.OFFSHORE_CONTAINER WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreContainerProcessorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore container flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As OffshoreContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore container extracts for sanction screening.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As OffshoreContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore container allocates so finance can reconcile.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore container allocates when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreContainerOpen(ByVal remarks As String) As List(Of OffshoreContainerProcessorRow)
            Dim result As New List(Of OffshoreContainerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, OFFSHORE_REF, RESERVE_AMOUNT, STATUS_CODE, REMARKS FROM dbo.OFFSHORE_CONTAINER WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreContainerProcessorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore container allocates for the monthly bordereau.
        ''' </summary>
        Public Function FindOffshoreContainerByPeriod(ByVal contactEmail As String) As List(Of OffshoreContainerProcessorRow)
            Dim result As New List(Of OffshoreContainerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, OFFSHORE_REF, RESERVE_AMOUNT, STATUS_CODE, REMARKS FROM dbo.OFFSHORE_CONTAINER WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreContainerProcessorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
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
