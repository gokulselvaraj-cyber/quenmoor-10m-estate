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

    ''' <summary>Broker inspection record as stored by the back office.</summary>
    Public Class BrokerInspectionRepositoryRow
        Public Property InspectionNo As String
        Public Property BrokerRef As String
        Public Property InsuredName As String
        Public Property Quantity As Integer
        Public Property CancelledFlag As Boolean
        Public Property CreatedTs As DateTime
        Public Property CountryCode As String
        Public Property ContainerCount As Integer
        Public Property SumInsured As Decimal
        Public Property TaxAmount As Decimal
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Broker inspection recalculates when the vessel changes flag.
    ''' </summary>
    Public Class BrokerInspectionRepository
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
        ''' Broker inspection validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInspectionNo(ByVal rec As BrokerInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InspectionNo) Then
                problems.Add("Inspection no is required")
            ElseIf rec.InspectionNo.Length > 12 Then
                problems.Add("Inspection no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker inspection archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker inspection reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As BrokerInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker inspection screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As BrokerInspectionRepositoryRow) As List(Of String)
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
        ''' Broker inspection re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As BrokerInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker inspection reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As BrokerInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1999, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker inspection posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As BrokerInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker inspection allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As BrokerInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker inspection posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As BrokerInspectionRepositoryRow) As List(Of String)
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
        ''' Broker inspection re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As BrokerInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker inspection re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As BrokerInspectionRepositoryRow) As List(Of String)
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
        ''' Broker inspection approves for the monthly bordereau.
        ''' </summary>
        Public Function FindBrokerInspectionOpen(ByVal cancelledFlag As Boolean) As List(Of BrokerInspectionRepositoryRow)
            Dim result As New List(Of BrokerInspectionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM dbo.BROKER_INSPECTION WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerInspectionRepositoryRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker inspection reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInspectionNo2(ByVal rec As BrokerInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InspectionNo) Then
                problems.Add("Inspection no is required")
            ElseIf rec.InspectionNo.Length > 12 Then
                problems.Add("Inspection no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker inspection flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As BrokerInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker inspection re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As BrokerInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
