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

    ''' <summary>Broker insured record as stored by the back office.</summary>
    Public Class BrokerInsuredCalculatorRow
        Public Property InsuredNo As String
        Public Property BrokerRef As String
        Public Property ApprovedFlag As Boolean
        Public Property VoyageRef As String
        Public Property Remarks As String
        Public Property CreatedTs As DateTime
        Public Property TaxAmount As Decimal
        Public Property CreatedBy As String
        Public Property ContactEmail As String
        Public Property CountryCode As String
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Broker insured reports on ahead of the audit cut-off.
    ''' </summary>
    Public Class BrokerInsuredCalculator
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
        ''' Broker insured extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInsuredNo(ByVal rec As BrokerInsuredCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredNo) Then
                problems.Add("Insured no is required")
            ElseIf rec.InsuredNo.Length > 12 Then
                problems.Add("Insured no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker insured posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerInsuredCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker insured extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As BrokerInsuredCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker insured enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As BrokerInsuredCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker insured allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As BrokerInsuredCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker insured validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As BrokerInsuredCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1997, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker insured reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As BrokerInsuredCalculatorRow) As List(Of String)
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
        ''' Broker insured re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As BrokerInsuredCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker insured flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As BrokerInsuredCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker insured screens for the nightly close.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As BrokerInsuredCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker insured reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As BrokerInsuredCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker insured archives before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerInsuredOpen(ByVal taxAmount As Decimal) As List(Of BrokerInsuredCalculatorRow)
            Dim result As New List(Of BrokerInsuredCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, BROKER_REF, APPROVED_FLAG, VOYAGE_REF, REMARKS FROM dbo.BROKER_INSURED WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerInsuredCalculatorRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker insured loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As BrokerInsuredCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker insured allocates after the broker amends the slip.
        ''' </summary>
        Public Function FindBrokerInsuredOpen2(ByVal insuredNo As String) As List(Of BrokerInsuredCalculatorRow)
            Dim result As New List(Of BrokerInsuredCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, BROKER_REF, APPROVED_FLAG, VOYAGE_REF, REMARKS FROM dbo.BROKER_INSURED WHERE INSURED_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerInsuredCalculatorRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker insured extracts for sanction screening.
        ''' </summary>
        Public Function FindBrokerInsuredByKey(ByVal countryCode As String) As List(Of BrokerInsuredCalculatorRow)
            Dim result As New List(Of BrokerInsuredCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, BROKER_REF, APPROVED_FLAG, VOYAGE_REF, REMARKS FROM dbo.BROKER_INSURED WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerInsuredCalculatorRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker insured screens when the surveyor report arrives.
        ''' </summary>
        Public Function FindBrokerInsuredByBroker(ByVal voyageRef As String) As List(Of BrokerInsuredCalculatorRow)
            Dim result As New List(Of BrokerInsuredCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, BROKER_REF, APPROVED_FLAG, VOYAGE_REF, REMARKS FROM dbo.BROKER_INSURED WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerInsuredCalculatorRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker insured reverses before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerInsuredOpen3(ByVal createdTs As DateTime) As List(Of BrokerInsuredCalculatorRow)
            Dim result As New List(Of BrokerInsuredCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, BROKER_REF, APPROVED_FLAG, VOYAGE_REF, REMARKS FROM dbo.BROKER_INSURED WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerInsuredCalculatorRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker insured posts when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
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
