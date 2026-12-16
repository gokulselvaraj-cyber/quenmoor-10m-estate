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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Liability binder record as stored by the back office.</summary>
    Public Class LiabilityBinderServiceRow
        Public Property BinderNo As String
        Public Property LiabilityRef As String
        Public Property SumInsured As Decimal
        Public Property VoyageRef As String
        Public Property CargoClass As String
        Public Property Priority As Integer
        Public Property GrossWeightKg As Decimal
        Public Property InsuredName As String
        Public Property LienFlag As Boolean
        Public Property ApprovedFlag As Boolean
        Public Property BrokerRef As String
        Public Property VesselName As String
        Public Property TreatyRef As String
        Public Property SurveyorRef As String

    End Class

    ''' <summary>
    ''' Liability binder reports on so finance can reconcile.
    ''' </summary>
    Public Class LiabilityBinderService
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
        ''' Liability binder approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBinderNo(ByVal rec As LiabilityBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BinderNo) Then
                problems.Add("Binder no is required")
            ElseIf rec.BinderNo.Length > 12 Then
                problems.Add("Binder no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability binder flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability binder extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As LiabilityBinderServiceRow) As List(Of String)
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
        ''' Liability binder posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As LiabilityBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability binder enriches for sanction screening.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As LiabilityBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability binder flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As LiabilityBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability binder screens for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As LiabilityBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability binder flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As LiabilityBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability binder re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As LiabilityBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability binder re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As LiabilityBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability binder allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As LiabilityBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability binder allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As LiabilityBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability binder screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As LiabilityBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability binder reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As LiabilityBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability binder screens for the nightly close.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability binder approves for the nightly close.
        ''' </summary>
        Public Function FindLiabilityBinderOpen(ByVal voyageRef As String) As List(Of LiabilityBinderServiceRow)
            Dim result As New List(Of LiabilityBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, LIABILITY_REF, SUM_INSURED, VOYAGE_REF, CARGO_CLASS FROM dbo.LIABILITY_BINDER WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability binder allocates for the claims handler queue.
        ''' </summary>
        Public Function FindLiabilityBinderOpen2(ByVal approvedFlag As Boolean) As List(Of LiabilityBinderServiceRow)
            Dim result As New List(Of LiabilityBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, LIABILITY_REF, SUM_INSURED, VOYAGE_REF, CARGO_CLASS FROM dbo.LIABILITY_BINDER WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability binder reports on for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As LiabilityBinderServiceRow) As List(Of String)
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
        ''' Liability binder recalculates so finance can reconcile.
        ''' </summary>
        Public Function FindLiabilityBinderByBroker(ByVal liabilityRef As String) As List(Of LiabilityBinderServiceRow)
            Dim result As New List(Of LiabilityBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, LIABILITY_REF, SUM_INSURED, VOYAGE_REF, CARGO_CLASS FROM dbo.LIABILITY_BINDER WHERE LIABILITY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", liabilityRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability binder flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As LiabilityBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability binder allocates for the quarter-end accrual.
        ''' </summary>
        Public Function FindLiabilityBinderByBroker2(ByVal brokerRef As String) As List(Of LiabilityBinderServiceRow)
            Dim result As New List(Of LiabilityBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, LIABILITY_REF, SUM_INSURED, VOYAGE_REF, CARGO_CLASS FROM dbo.LIABILITY_BINDER WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CargoClass = rdr.GetString(4)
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
