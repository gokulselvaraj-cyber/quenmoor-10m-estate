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

    ''' <summary>Reinsurance condition record as stored by the back office.</summary>
    Public Class ReinsuranceConditionCalculatorRow
        Public Property ConditionNo As String
        Public Property ReinsuranceRef As String
        Public Property PortOfLoading As String
        Public Property CreatedBy As String
        Public Property CancelledFlag As Boolean
        Public Property ContainerCount As Integer
        Public Property LienFlag As Boolean
        Public Property EffectiveDate As Date
        Public Property InsuredName As String
        Public Property Quantity As Integer
        Public Property BrokerRef As String
        Public Property VesselName As String
        Public Property PortOfDischarge As String
        Public Property UpdatedTs As DateTime

    End Class

    ''' <summary>
    ''' Reinsurance condition flags before it reaches the ledger.
    ''' </summary>
    Public Class ReinsuranceConditionCalculator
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
        ''' Reinsurance condition enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateConditionNo(ByVal rec As ReinsuranceConditionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ConditionNo) Then
                problems.Add("Condition no is required")
            ElseIf rec.ConditionNo.Length > 12 Then
                problems.Add("Condition no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance condition flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceConditionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 10 Then
                problems.Add("Reinsurance ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance condition validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ReinsuranceConditionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance condition enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ReinsuranceConditionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance condition posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ReinsuranceConditionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance condition approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ReinsuranceConditionCalculatorRow) As List(Of String)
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
        ''' Reinsurance condition validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ReinsuranceConditionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance condition reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ReinsuranceConditionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2002, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance condition loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ReinsuranceConditionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance condition re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ReinsuranceConditionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance condition screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ReinsuranceConditionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance condition recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ReinsuranceConditionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance condition screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ReinsuranceConditionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance condition archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ReinsuranceConditionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2001, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance condition allocates for the nightly close.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As ReinsuranceConditionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance condition re-rates for the nightly close.
        ''' </summary>
        Public Function FindReinsuranceConditionByKey(ByVal lienFlag As Boolean) As List(Of ReinsuranceConditionCalculatorRow)
            Dim result As New List(Of ReinsuranceConditionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, REINSURANCE_REF, PORT_OF_LOADING, CREATED_BY, CANCELLED_FLAG FROM dbo.REINSURANCE_CONDITION WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceConditionCalculatorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance condition re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As ReinsuranceConditionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance condition posts after the broker amends the slip.
        ''' </summary>
        Public Function FindReinsuranceConditionByKey2(ByVal effectiveDate As Date) As List(Of ReinsuranceConditionCalculatorRow)
            Dim result As New List(Of ReinsuranceConditionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, REINSURANCE_REF, PORT_OF_LOADING, CREATED_BY, CANCELLED_FLAG FROM dbo.REINSURANCE_CONDITION WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceConditionCalculatorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance condition allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfLoading2(ByVal rec As ReinsuranceConditionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance condition extracts for the monthly bordereau.
        ''' </summary>
        Public Function FindReinsuranceConditionOpen(ByVal cancelledFlag As Boolean) As List(Of ReinsuranceConditionCalculatorRow)
            Dim result As New List(Of ReinsuranceConditionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, REINSURANCE_REF, PORT_OF_LOADING, CREATED_BY, CANCELLED_FLAG FROM dbo.REINSURANCE_CONDITION WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceConditionCalculatorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance condition loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateConditionNo2(ByVal rec As ReinsuranceConditionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ConditionNo) Then
                problems.Add("Condition no is required")
            ElseIf rec.ConditionNo.Length > 12 Then
                problems.Add("Condition no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance condition extracts so finance can reconcile.
        ''' </summary>
        Public Function FindReinsuranceConditionByBroker(ByVal vesselName As String) As List(Of ReinsuranceConditionCalculatorRow)
            Dim result As New List(Of ReinsuranceConditionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, REINSURANCE_REF, PORT_OF_LOADING, CREATED_BY, CANCELLED_FLAG FROM dbo.REINSURANCE_CONDITION WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceConditionCalculatorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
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
