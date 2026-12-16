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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Emea marine lineslip record as stored by the back office.</summary>
    Public Class EmeaMarineLineslipServiceRow
        Public Property LineslipNo As String
        Public Property MarineRef As String
        Public Property BrokerRef As String
        Public Property CreatedBy As String
        Public Property CountryCode As String
        Public Property ContainerCount As Integer
        Public Property SettlementDate As Date
        Public Property NetAmount As Decimal
        Public Property Quantity As Integer
        Public Property PerilCode As String
        Public Property CancelledFlag As Boolean
        Public Property InsuredName As String
        Public Property LienFlag As Boolean

    End Class

    ''' <summary>
    ''' Emea marine lineslip archives before it reaches the ledger.
    ''' </summary>
    Public Class EmeaMarineLineslipService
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
        ''' Emea marine lineslip posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineslipNo(ByVal rec As EmeaMarineLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LineslipNo) Then
                problems.Add("Lineslip no is required")
            ElseIf rec.LineslipNo.Length > 12 Then
                problems.Add("Lineslip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine lineslip reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As EmeaMarineLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 12 Then
                problems.Add("Marine ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine lineslip re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaMarineLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine lineslip allocates for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaMarineLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine lineslip reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaMarineLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine lineslip extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaMarineLineslipServiceRow) As List(Of String)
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
        ''' Emea marine lineslip extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaMarineLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1997, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine lineslip flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaMarineLineslipServiceRow) As List(Of String)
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
        ''' Emea marine lineslip screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaMarineLineslipServiceRow) As List(Of String)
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
        ''' Emea marine lineslip reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaMarineLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine lineslip flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaMarineLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine lineslip flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaMarineLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine lineslip validates for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaMarineLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine lineslip archives for sanction screening.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea marine lineslip allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As EmeaMarineLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1996, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine lineslip validates for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaMarineLineslipByStatus(ByVal cancelledFlag As Boolean) As List(Of EmeaMarineLineslipServiceRow)
            Dim result As New List(Of EmeaMarineLineslipServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, MARINE_REF, BROKER_REF, CREATED_BY, COUNTRY_CODE FROM dbo.EMEA_MARINE_LINESLIP WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineLineslipServiceRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea marine lineslip posts once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
