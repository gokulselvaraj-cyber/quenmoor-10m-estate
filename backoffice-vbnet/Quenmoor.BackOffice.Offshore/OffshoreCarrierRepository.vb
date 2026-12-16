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

    ''' <summary>Offshore carrier record as stored by the back office.</summary>
    Public Class OffshoreCarrierRepositoryRow
        Public Property CarrierNo As String
        Public Property OffshoreRef As String
        Public Property NetAmount As Decimal
        Public Property CargoClass As String
        Public Property SettlementDate As Date
        Public Property VoyageRef As String
        Public Property CreatedTs As DateTime
        Public Property PerilCode As String
        Public Property GrossAmount As Decimal
        Public Property InsuredName As String
        Public Property VesselName As String

    End Class

    ''' <summary>
    ''' Offshore carrier archives for sanction screening.
    ''' </summary>
    Public Class OffshoreCarrierRepository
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
        ''' Offshore carrier reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCarrierNo(ByVal rec As OffshoreCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CarrierNo) Then
                problems.Add("Carrier no is required")
            ElseIf rec.CarrierNo.Length > 12 Then
                problems.Add("Carrier no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore carrier approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore carrier archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As OffshoreCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore carrier loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As OffshoreCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore carrier enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As OffshoreCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1998, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore carrier posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As OffshoreCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore carrier enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As OffshoreCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2001, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore carrier screens for the claims handler queue.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As OffshoreCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore carrier extracts for the nightly close.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreCarrierRepositoryRow) As List(Of String)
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
        ''' Offshore carrier reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As OffshoreCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore carrier reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As OffshoreCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore carrier re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshoreCarrierOpen(ByVal voyageRef As String) As List(Of OffshoreCarrierRepositoryRow)
            Dim result As New List(Of OffshoreCarrierRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM dbo.OFFSHORE_CARRIER WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCarrierRepositoryRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore carrier allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As OffshoreCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1995, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore carrier extracts after the broker amends the slip.
        ''' </summary>
        Public Function FindOffshoreCarrierOpen2(ByVal netAmount As Decimal) As List(Of OffshoreCarrierRepositoryRow)
            Dim result As New List(Of OffshoreCarrierRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM dbo.OFFSHORE_CARRIER WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCarrierRepositoryRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore carrier posts when the vessel changes flag.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore carrier reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore carrier screens for the quarter-end accrual.
        ''' </summary>
        Public Function FindOffshoreCarrierByKey(ByVal offshoreRef As String) As List(Of OffshoreCarrierRepositoryRow)
            Dim result As New List(Of OffshoreCarrierRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM dbo.OFFSHORE_CARRIER WHERE OFFSHORE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", offshoreRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCarrierRepositoryRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore carrier posts for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As OffshoreCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
