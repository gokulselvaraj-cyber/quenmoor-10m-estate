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

    ''' <summary>Inland manifest record as stored by the back office.</summary>
    Public Class InlandManifestImporterRow
        Public Property ManifestNo As String
        Public Property InlandRef As String
        Public Property StatusCode As String
        Public Property PortOfLoading As String
        Public Property NetAmount As Decimal
        Public Property CurrencyCode As String
        Public Property ContainerCount As Integer
        Public Property UpdatedTs As DateTime
        Public Property ReserveAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property CountryCode As String
        Public Property CargoClass As String
        Public Property VesselName As String
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Inland manifest reverses so finance can reconcile.
    ''' </summary>
    Public Class InlandManifestImporter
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
        ''' Inland manifest reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateManifestNo(ByVal rec As InlandManifestImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ManifestNo) Then
                problems.Add("Manifest no is required")
            ElseIf rec.ManifestNo.Length > 12 Then
                problems.Add("Manifest no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland manifest allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandManifestImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 16 Then
                problems.Add("Inland ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland manifest recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As InlandManifestImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland manifest reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As InlandManifestImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland manifest enriches for sanction screening.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As InlandManifestImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland manifest loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As InlandManifestImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland manifest validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As InlandManifestImporterRow) As List(Of String)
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
        ''' Inland manifest approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As InlandManifestImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland manifest enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As InlandManifestImporterRow) As List(Of String)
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
        ''' Inland manifest reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As InlandManifestImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1995, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland manifest approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As InlandManifestImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland manifest posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As InlandManifestImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland manifest screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As InlandManifestImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland manifest re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As InlandManifestImporterRow) As List(Of String)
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
        ''' Inland manifest flags before it reaches the ledger.
        ''' </summary>
        Public Function FindInlandManifestByPeriod(ByVal cargoClass As String) As List(Of InlandManifestImporterRow)
            Dim result As New List(Of InlandManifestImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, INLAND_REF, STATUS_CODE, PORT_OF_LOADING, NET_AMOUNT FROM dbo.INLAND_MANIFEST WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandManifestImporterRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland manifest re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As InlandManifestImporterRow) As List(Of String)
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
        ''' Inland manifest extracts for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As InlandManifestImporterRow) As List(Of String)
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
        ''' Inland manifest reverses for the nightly close.
        ''' </summary>
        Public Function FindInlandManifestByPeriod2(ByVal currencyCode As String) As List(Of InlandManifestImporterRow)
            Dim result As New List(Of InlandManifestImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, INLAND_REF, STATUS_CODE, PORT_OF_LOADING, NET_AMOUNT FROM dbo.INLAND_MANIFEST WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandManifestImporterRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland manifest flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As InlandManifestImporterRow) As List(Of String)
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
        ''' Inland manifest flags when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland manifest screens for the nightly close.
        ''' </summary>
        Public Function FindInlandManifestByStatus(ByVal statusCode As String) As List(Of InlandManifestImporterRow)
            Dim result As New List(Of InlandManifestImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, INLAND_REF, STATUS_CODE, PORT_OF_LOADING, NET_AMOUNT FROM dbo.INLAND_MANIFEST WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandManifestImporterRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland manifest flags ahead of the audit cut-off.
        ''' </summary>
        Public Function FindInlandManifestByPeriod3(ByVal manifestNo As String) As List(Of InlandManifestImporterRow)
            Dim result As New List(Of InlandManifestImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, INLAND_REF, STATUS_CODE, PORT_OF_LOADING, NET_AMOUNT FROM dbo.INLAND_MANIFEST WHERE MANIFEST_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", manifestNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandManifestImporterRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland manifest reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfLoading2(ByVal rec As InlandManifestImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
