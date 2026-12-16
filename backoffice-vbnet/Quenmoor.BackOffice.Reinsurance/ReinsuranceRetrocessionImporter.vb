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
    Public Class ReinsuranceRetrocessionImporterRow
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
    ''' Reinsurance retrocession archives for the nightly close.
    ''' </summary>
    Public Class ReinsuranceRetrocessionImporter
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
        ''' Reinsurance retrocession flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRetrocessionNo(ByVal rec As ReinsuranceRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RetrocessionNo) Then
                problems.Add("Retrocession no is required")
            ElseIf rec.RetrocessionNo.Length > 12 Then
                problems.Add("Retrocession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ReinsuranceRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ReinsuranceRetrocessionImporterRow) As List(Of String)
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
        ''' Reinsurance retrocession enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ReinsuranceRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ReinsuranceRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession enriches for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ReinsuranceRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As ReinsuranceRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession extracts for sanction screening.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ReinsuranceRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ReinsuranceRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2004, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ReinsuranceRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ReinsuranceRetrocessionImporterRow) As List(Of String)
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
        ''' Reinsurance retrocession reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ReinsuranceRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession allocates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance retrocession reports on for sanction screening.
        ''' </summary>
        Public Function FindReinsuranceRetrocessionOpen(ByVal lienFlag As Boolean) As List(Of ReinsuranceRetrocessionImporterRow)
            Dim result As New List(Of ReinsuranceRetrocessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM dbo.REINSURANCE_RETROCESSION WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceRetrocessionImporterRow()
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
        ''' Reinsurance retrocession screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As ReinsuranceRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateRetrocessionNo2(ByVal rec As ReinsuranceRetrocessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RetrocessionNo) Then
                problems.Add("Retrocession no is required")
            ElseIf rec.RetrocessionNo.Length > 12 Then
                problems.Add("Retrocession no is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
