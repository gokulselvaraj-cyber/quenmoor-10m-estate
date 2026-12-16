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

Namespace Quenmoor.BackOffice.Broker

    ''' <summary>Emea broker lineslip record as stored by the back office.</summary>
    Public Class EmeaBrokerLineslipServiceRow
        Public Property LineslipNo As String
        Public Property BrokerRef As String
        Public Property InsuredName As String
        Public Property StatusCode As String
        Public Property DeductibleAmount As Decimal
        Public Property ReserveAmount As Decimal
        Public Property ExpiryDate As Date
        Public Property GrossWeightKg As Decimal
        Public Property EffectiveDate As Date
        Public Property CreatedTs As DateTime
        Public Property LienFlag As Boolean

    End Class

    ''' <summary>
    ''' Emea broker lineslip extracts for sanction screening.
    ''' </summary>
    Public Class EmeaBrokerLineslipService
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
        ''' Emea broker lineslip posts for the nightly close.
        ''' </summary>
        Private Function ValidateLineslipNo(ByVal rec As EmeaBrokerLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LineslipNo) Then
                problems.Add("Lineslip no is required")
            ElseIf rec.LineslipNo.Length > 12 Then
                problems.Add("Lineslip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker lineslip screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaBrokerLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker lineslip allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaBrokerLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker lineslip screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaBrokerLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker lineslip extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaBrokerLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker lineslip allocates for the nightly close.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaBrokerLineslipServiceRow) As List(Of String)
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
        ''' Emea broker lineslip recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaBrokerLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2010, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker lineslip allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaBrokerLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker lineslip allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaBrokerLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2008, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker lineslip enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaBrokerLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1999, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker lineslip flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaBrokerLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker lineslip recalculates when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaBrokerLineslipByPeriod(ByVal effectiveDate As Date) As List(Of EmeaBrokerLineslipServiceRow)
            Dim result As New List(Of EmeaBrokerLineslipServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, BROKER_REF, INSURED_NAME, STATUS_CODE, DEDUCTIBLE_AMOUNT FROM dbo.EMEA_BROKER_LINESLIP WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerLineslipServiceRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker lineslip reports on for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaBrokerLineslipByStatus(ByVal brokerRef As String) As List(Of EmeaBrokerLineslipServiceRow)
            Dim result As New List(Of EmeaBrokerLineslipServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, BROKER_REF, INSURED_NAME, STATUS_CODE, DEDUCTIBLE_AMOUNT FROM dbo.EMEA_BROKER_LINESLIP WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerLineslipServiceRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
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
