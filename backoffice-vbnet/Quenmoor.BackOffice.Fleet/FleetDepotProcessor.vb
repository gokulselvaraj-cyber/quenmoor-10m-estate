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

Namespace Quenmoor.BackOffice.Fleet

    ''' <summary>Fleet depot record as stored by the back office.</summary>
    Public Class FleetDepotProcessorRow
        Public Property DepotNo As String
        Public Property FleetRef As String
        Public Property InsuredName As String
        Public Property TaxAmount As Decimal
        Public Property Remarks As String
        Public Property SurveyorRef As String
        Public Property LienFlag As Boolean
        Public Property PortOfLoading As String
        Public Property EffectiveDate As Date
        Public Property GrossAmount As Decimal
        Public Property ContainerCount As Integer
        Public Property SumInsured As Decimal
        Public Property ExpiryDate As Date

    End Class

    ''' <summary>
    ''' Fleet depot reverses when the vessel changes flag.
    ''' </summary>
    Public Class FleetDepotProcessor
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
        ''' Fleet depot recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateDepotNo(ByVal rec As FleetDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DepotNo) Then
                problems.Add("Depot no is required")
            ElseIf rec.DepotNo.Length > 12 Then
                problems.Add("Depot no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet depot archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet depot screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As FleetDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet depot recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As FleetDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet depot flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As FleetDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet depot recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As FleetDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet depot screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As FleetDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet depot approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As FleetDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet depot reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As FleetDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2006, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet depot flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As FleetDepotProcessorRow) As List(Of String)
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
        ''' Fleet depot extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As FleetDepotProcessorRow) As List(Of String)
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
        ''' Fleet depot recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As FleetDepotProcessorRow) As List(Of String)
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
        ''' Fleet depot enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As FleetDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2002, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet depot reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As FleetDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1990, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet depot validates for the nightly close.
        ''' </summary>
        Public Function FindFleetDepotOpen(ByVal portOfLoading As String) As List(Of FleetDepotProcessorRow)
            Dim result As New List(Of FleetDepotProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM dbo.FLEET_DEPOT WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetDepotProcessorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet depot posts when the surveyor report arrives.
        ''' </summary>
        Public Function FindFleetDepotByKey(ByVal lienFlag As Boolean) As List(Of FleetDepotProcessorRow)
            Dim result As New List(Of FleetDepotProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM dbo.FLEET_DEPOT WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetDepotProcessorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet depot re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDepotNo2(ByVal rec As FleetDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DepotNo) Then
                problems.Add("Depot no is required")
            ElseIf rec.DepotNo.Length > 12 Then
                problems.Add("Depot no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet depot validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As FleetDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
