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

    ''' <summary>Emea broker treaty record as stored by the back office.</summary>
    Public Class EmeaBrokerTreatyServiceRow
        Public Property TreatyNo As String
        Public Property BrokerRef As String
        Public Property LienFlag As Boolean
        Public Property TaxAmount As Decimal
        Public Property CreatedTs As DateTime
        Public Property VesselName As String
        Public Property Remarks As String
        Public Property EffectiveDate As Date
        Public Property CancelledFlag As Boolean
        Public Property PortOfDischarge As String
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Emea broker treaty posts for the quarter-end accrual.
    ''' </summary>
    Public Class EmeaBrokerTreatyService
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
        ''' Emea broker treaty loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTreatyNo(ByVal rec As EmeaBrokerTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyNo) Then
                problems.Add("Treaty no is required")
            ElseIf rec.TreatyNo.Length > 12 Then
                problems.Add("Treaty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker treaty validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaBrokerTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker treaty validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaBrokerTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker treaty approves for the nightly close.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaBrokerTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker treaty posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaBrokerTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker treaty recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaBrokerTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker treaty reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaBrokerTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker treaty posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaBrokerTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1998, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker treaty allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaBrokerTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker treaty reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaBrokerTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker treaty reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaBrokerTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker treaty screens before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaBrokerTreatyOpen(ByVal vesselName As String) As List(Of EmeaBrokerTreatyServiceRow)
            Dim result As New List(Of EmeaBrokerTreatyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, BROKER_REF, LIEN_FLAG, TAX_AMOUNT, CREATED_TS FROM dbo.EMEA_BROKER_TREATY WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerTreatyServiceRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker treaty recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As EmeaBrokerTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker treaty approves when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaBrokerTreatyByBroker(ByVal countryCode As String) As List(Of EmeaBrokerTreatyServiceRow)
            Dim result As New List(Of EmeaBrokerTreatyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, BROKER_REF, LIEN_FLAG, TAX_AMOUNT, CREATED_TS FROM dbo.EMEA_BROKER_TREATY WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerTreatyServiceRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker treaty reports on when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaBrokerTreatyByPeriod(ByVal cancelledFlag As Boolean) As List(Of EmeaBrokerTreatyServiceRow)
            Dim result As New List(Of EmeaBrokerTreatyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, BROKER_REF, LIEN_FLAG, TAX_AMOUNT, CREATED_TS FROM dbo.EMEA_BROKER_TREATY WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerTreatyServiceRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker treaty screens for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaBrokerTreatyByStatus(ByVal portOfDischarge As String) As List(Of EmeaBrokerTreatyServiceRow)
            Dim result As New List(Of EmeaBrokerTreatyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, BROKER_REF, LIEN_FLAG, TAX_AMOUNT, CREATED_TS FROM dbo.EMEA_BROKER_TREATY WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerTreatyServiceRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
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
