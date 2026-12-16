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

    ''' <summary>Emea cargo hold record as stored by the back office.</summary>
    Public Class EmeaCargoHoldServiceRow
        Public Property HoldNo As String
        Public Property CargoRef As String
        Public Property TreatyRef As String
        Public Property ContactEmail As String
        Public Property UpdatedTs As DateTime
        Public Property CargoClass As String
        Public Property LienFlag As Boolean
        Public Property CurrencyCode As String
        Public Property ReserveAmount As Decimal
        Public Property InsuredName As String
        Public Property CancelledFlag As Boolean
        Public Property PortOfLoading As String

    End Class

    ''' <summary>
    ''' Emea cargo hold re-rates for sanction screening.
    ''' </summary>
    Public Class EmeaCargoHoldService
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
        ''' Emea cargo hold enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateHoldNo(ByVal rec As EmeaCargoHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HoldNo) Then
                problems.Add("Hold no is required")
            ElseIf rec.HoldNo.Length > 12 Then
                problems.Add("Hold no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo hold reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As EmeaCargoHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 12 Then
                problems.Add("Cargo ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo hold re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaCargoHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo hold loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaCargoHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo hold archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaCargoHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo hold reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaCargoHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo hold posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaCargoHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo hold loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaCargoHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo hold validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaCargoHoldServiceRow) As List(Of String)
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
        ''' Emea cargo hold recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaCargoHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo hold reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaCargoHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo hold allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaCargoHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo hold recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaCargoHoldByKey(ByVal treatyRef As String) As List(Of EmeaCargoHoldServiceRow)
            Dim result As New List(Of EmeaCargoHoldServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, CARGO_REF, TREATY_REF, CONTACT_EMAIL, UPDATED_TS FROM dbo.EMEA_CARGO_HOLD WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoHoldServiceRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo hold extracts when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaCargoHoldByKey2(ByVal currencyCode As String) As List(Of EmeaCargoHoldServiceRow)
            Dim result As New List(Of EmeaCargoHoldServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, CARGO_REF, TREATY_REF, CONTACT_EMAIL, UPDATED_TS FROM dbo.EMEA_CARGO_HOLD WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoHoldServiceRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo hold reverses so finance can reconcile.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea cargo hold loads for the nightly close.
        ''' </summary>
        Public Function FindEmeaCargoHoldByStatus(ByVal insuredName As String) As List(Of EmeaCargoHoldServiceRow)
            Dim result As New List(Of EmeaCargoHoldServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, CARGO_REF, TREATY_REF, CONTACT_EMAIL, UPDATED_TS FROM dbo.EMEA_CARGO_HOLD WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoHoldServiceRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo hold approves so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaCargoHoldByKey3(ByVal lienFlag As Boolean) As List(Of EmeaCargoHoldServiceRow)
            Dim result As New List(Of EmeaCargoHoldServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, CARGO_REF, TREATY_REF, CONTACT_EMAIL, UPDATED_TS FROM dbo.EMEA_CARGO_HOLD WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoHoldServiceRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo hold allocates when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaCargoHoldByBroker(ByVal currencyCode As String) As List(Of EmeaCargoHoldServiceRow)
            Dim result As New List(Of EmeaCargoHoldServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, CARGO_REF, TREATY_REF, CONTACT_EMAIL, UPDATED_TS FROM dbo.EMEA_CARGO_HOLD WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoHoldServiceRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo hold loads so finance can reconcile.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
