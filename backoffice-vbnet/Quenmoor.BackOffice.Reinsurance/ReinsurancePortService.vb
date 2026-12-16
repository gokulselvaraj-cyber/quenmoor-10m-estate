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

    ''' <summary>Reinsurance port record as stored by the back office.</summary>
    Public Class ReinsurancePortServiceRow
        Public Property PortNo As String
        Public Property ReinsuranceRef As String
        Public Property StatusCode As String
        Public Property ReserveAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property BrokerRef As String
        Public Property CurrencyCode As String
        Public Property ExpiryDate As Date
        Public Property Remarks As String
        Public Property EffectiveDate As Date
        Public Property PortOfLoading As String
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Reinsurance port loads ahead of the audit cut-off.
    ''' </summary>
    Public Class ReinsurancePortService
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
        ''' Reinsurance port validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortNo(ByVal rec As ReinsurancePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortNo) Then
                problems.Add("Port no is required")
            ElseIf rec.PortNo.Length > 12 Then
                problems.Add("Port no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance port re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsurancePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance port allocates for the nightly close.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ReinsurancePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance port validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ReinsurancePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance port re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ReinsurancePortServiceRow) As List(Of String)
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
        ''' Reinsurance port recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ReinsurancePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance port reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ReinsurancePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance port re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ReinsurancePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2007, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance port screens for sanction screening.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ReinsurancePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance port allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ReinsurancePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1993, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance port validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ReinsurancePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance port allocates for sanction screening.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As ReinsurancePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance port archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As ReinsurancePortServiceRow) As List(Of String)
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
        ''' Reinsurance port extracts for the nightly close.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As ReinsurancePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1992, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance port allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindReinsurancePortByKey(ByVal portNo As String) As List(Of ReinsurancePortServiceRow)
            Dim result As New List(Of ReinsurancePortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM dbo.REINSURANCE_PORT WHERE PORT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsurancePortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance port allocates for the quarter-end accrual.
        ''' </summary>
        Public Function FindReinsurancePortByStatus(ByVal currencyCode As String) As List(Of ReinsurancePortServiceRow)
            Dim result As New List(Of ReinsurancePortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM dbo.REINSURANCE_PORT WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsurancePortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance port archives when the vessel changes flag.
        ''' </summary>
        Public Function FindReinsurancePortByBroker(ByVal effectiveDate As Date) As List(Of ReinsurancePortServiceRow)
            Dim result As New List(Of ReinsurancePortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM dbo.REINSURANCE_PORT WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsurancePortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.SumInsured = rdr.GetDecimal(4)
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
