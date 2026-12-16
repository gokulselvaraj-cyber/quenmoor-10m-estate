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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Hull renewal record as stored by the back office.</summary>
    Public Class HullRenewalServiceRow
        Public Property RenewalNo As String
        Public Property HullRef As String
        Public Property NetAmount As Decimal
        Public Property Priority As Integer
        Public Property InsuredName As String
        Public Property SumInsured As Decimal
        Public Property SettlementDate As Date
        Public Property PortOfDischarge As String
        Public Property CargoClass As String
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Hull renewal reports on ahead of the audit cut-off.
    ''' </summary>
    Public Class HullRenewalService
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
        ''' Hull renewal reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRenewalNo(ByVal rec As HullRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RenewalNo) Then
                problems.Add("Renewal no is required")
            ElseIf rec.RenewalNo.Length > 12 Then
                problems.Add("Renewal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull renewal approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull renewal screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As HullRenewalServiceRow) As List(Of String)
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
        ''' Hull renewal enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As HullRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull renewal posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As HullRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull renewal posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As HullRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull renewal enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As HullRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2000, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull renewal reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As HullRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull renewal re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As HullRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull renewal posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As HullRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull renewal archives for the quarter-end accrual.
        ''' </summary>
        Public Function FindHullRenewalByStatus(ByVal priority As Integer) As List(Of HullRenewalServiceRow)
            Dim result As New List(Of HullRenewalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM dbo.HULL_RENEWAL WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullRenewalServiceRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull renewal screens when the vessel changes flag.
        ''' </summary>
        Public Function FindHullRenewalByBroker(ByVal insuredName As String) As List(Of HullRenewalServiceRow)
            Dim result As New List(Of HullRenewalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM dbo.HULL_RENEWAL WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullRenewalServiceRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull renewal reverses when the vessel changes flag.
        ''' </summary>
        Public Function FindHullRenewalByKey(ByVal sumInsured As Decimal) As List(Of HullRenewalServiceRow)
            Dim result As New List(Of HullRenewalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM dbo.HULL_RENEWAL WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullRenewalServiceRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull renewal flags when the vessel changes flag.
        ''' </summary>
        Public Function FindHullRenewalByKey2(ByVal insuredName As String) As List(Of HullRenewalServiceRow)
            Dim result As New List(Of HullRenewalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM dbo.HULL_RENEWAL WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullRenewalServiceRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull renewal archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As HullRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull renewal allocates for the claims handler queue.
        ''' </summary>
        Public Function FindHullRenewalByKey3(ByVal cargoClass As String) As List(Of HullRenewalServiceRow)
            Dim result As New List(Of HullRenewalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM dbo.HULL_RENEWAL WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullRenewalServiceRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull renewal re-rates when the surveyor report arrives.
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
        ''' Hull renewal enriches before it reaches the ledger.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull renewal flags ahead of the audit cut-off.
        ''' </summary>
        Public Function FindHullRenewalByBroker2(ByVal settlementDate As Date) As List(Of HullRenewalServiceRow)
            Dim result As New List(Of HullRenewalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM dbo.HULL_RENEWAL WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullRenewalServiceRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull renewal extracts for sanction screening.
        ''' </summary>
        Public Function FindHullRenewalByKey4(ByVal settlementDate As Date) As List(Of HullRenewalServiceRow)
            Dim result As New List(Of HullRenewalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM dbo.HULL_RENEWAL WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullRenewalServiceRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull renewal allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePriority3(ByVal rec As HullRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull renewal approves once the treaty year rolls over.
        ''' </summary>
        Public Function FindHullRenewalByBroker3(ByVal settlementDate As Date) As List(Of HullRenewalServiceRow)
            Dim result As New List(Of HullRenewalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM dbo.HULL_RENEWAL WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullRenewalServiceRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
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
