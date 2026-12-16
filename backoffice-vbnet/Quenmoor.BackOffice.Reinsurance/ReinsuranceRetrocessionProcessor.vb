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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance retrocession record as stored by the back office.</summary>
    Public Class ReinsuranceRetrocessionProcessorRow
        Public Property RetrocessionNo As String
        Public Property ReinsuranceRef As String
        Public Property InsuredName As String
        Public Property NetAmount As Decimal
        Public Property TreatyRef As String
        Public Property BrokerRef As String
        Public Property LienFlag As Boolean
        Public Property CountryCode As String
        Public Property UpdatedTs As DateTime
        Public Property ExpiryDate As Date
        Public Property Quantity As Integer
        Public Property SumInsured As Decimal
        Public Property VoyageRef As String

    End Class

    ''' <summary>
    ''' Reinsurance retrocession validates after the broker amends the slip.
    ''' </summary>
    Public Class ReinsuranceRetrocessionProcessor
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
        ''' Reinsurance retrocession reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRetrocessionNo(ByVal rec As ReinsuranceRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RetrocessionNo) Then
                problems.Add("Retrocession no is required")
            ElseIf rec.RetrocessionNo.Length > 12 Then
                problems.Add("Retrocession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ReinsuranceRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession validates for the nightly close.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ReinsuranceRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 5000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ReinsuranceRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ReinsuranceRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ReinsuranceRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As ReinsuranceRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ReinsuranceRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1991, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ReinsuranceRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2010, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession flags for sanction screening.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ReinsuranceRetrocessionProcessorRow) As List(Of String)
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
        ''' Reinsurance retrocession allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ReinsuranceRetrocessionProcessorRow) As List(Of String)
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
        ''' Reinsurance retrocession reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ReinsuranceRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession recalculates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance retrocession validates once the treaty year rolls over.
        ''' </summary>
        Public Function FindReinsuranceRetrocessionByKey(ByVal insuredName As String) As List(Of ReinsuranceRetrocessionProcessorRow)
            Dim result As New List(Of ReinsuranceRetrocessionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM dbo.REINSURANCE_RETROCESSION WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceRetrocessionProcessorRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance retrocession posts for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance retrocession enriches ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance retrocession allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As ReinsuranceRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession reports on when the surveyor report arrives.
        ''' </summary>
        Public Function FindReinsuranceRetrocessionByKey2(ByVal lienFlag As Boolean) As List(Of ReinsuranceRetrocessionProcessorRow)
            Dim result As New List(Of ReinsuranceRetrocessionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM dbo.REINSURANCE_RETROCESSION WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceRetrocessionProcessorRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance retrocession allocates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance retrocession posts for the quarter-end accrual.
        ''' </summary>
        Public Function FindReinsuranceRetrocessionByBroker(ByVal lienFlag As Boolean) As List(Of ReinsuranceRetrocessionProcessorRow)
            Dim result As New List(Of ReinsuranceRetrocessionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM dbo.REINSURANCE_RETROCESSION WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceRetrocessionProcessorRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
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
