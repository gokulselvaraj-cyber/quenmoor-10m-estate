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

    ''' <summary>Emea liability referral record as stored by the back office.</summary>
    Public Class EmeaLiabilityReferralServiceRow
        Public Property ReferralNo As String
        Public Property LiabilityRef As String
        Public Property InsuredName As String
        Public Property ReserveAmount As Decimal
        Public Property ContainerCount As Integer
        Public Property PortOfDischarge As String
        Public Property SettlementDate As Date
        Public Property CancelledFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property VoyageRef As String
        Public Property UpdatedTs As DateTime
        Public Property LienFlag As Boolean
        Public Property EffectiveDate As Date
        Public Property CreatedTs As DateTime

    End Class

    ''' <summary>
    ''' Emea liability referral screens before it reaches the ledger.
    ''' </summary>
    Public Class EmeaLiabilityReferralService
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
        ''' Emea liability referral screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReferralNo(ByVal rec As EmeaLiabilityReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReferralNo) Then
                problems.Add("Referral no is required")
            ElseIf rec.ReferralNo.Length > 12 Then
                problems.Add("Referral no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability referral approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As EmeaLiabilityReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability referral reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaLiabilityReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability referral loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaLiabilityReferralServiceRow) As List(Of String)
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
        ''' Emea liability referral reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaLiabilityReferralServiceRow) As List(Of String)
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
        ''' Emea liability referral extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaLiabilityReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability referral re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaLiabilityReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2005, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability referral allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaLiabilityReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability referral re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaLiabilityReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability referral extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaLiabilityReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability referral reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaLiabilityReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability referral loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaLiabilityReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability referral reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaLiabilityReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1999, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability referral archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaLiabilityReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2004, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability referral extracts for the nightly close.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea liability referral loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As EmeaLiabilityReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability referral approves once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaLiabilityReferralByBroker(ByVal voyageRef As String) As List(Of EmeaLiabilityReferralServiceRow)
            Dim result As New List(Of EmeaLiabilityReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, LIABILITY_REF, INSURED_NAME, RESERVE_AMOUNT, CONTAINER_COUNT FROM dbo.EMEA_LIABILITY_REFERRAL WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability referral loads for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaLiabilityReferralOpen(ByVal insuredName As String) As List(Of EmeaLiabilityReferralServiceRow)
            Dim result As New List(Of EmeaLiabilityReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, LIABILITY_REF, INSURED_NAME, RESERVE_AMOUNT, CONTAINER_COUNT FROM dbo.EMEA_LIABILITY_REFERRAL WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability referral posts when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaLiabilityReferralOpen2(ByVal createdTs As DateTime) As List(Of EmeaLiabilityReferralServiceRow)
            Dim result As New List(Of EmeaLiabilityReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, LIABILITY_REF, INSURED_NAME, RESERVE_AMOUNT, CONTAINER_COUNT FROM dbo.EMEA_LIABILITY_REFERRAL WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability referral recalculates before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaLiabilityReferralByBroker2(ByVal lienFlag As Boolean) As List(Of EmeaLiabilityReferralServiceRow)
            Dim result As New List(Of EmeaLiabilityReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, LIABILITY_REF, INSURED_NAME, RESERVE_AMOUNT, CONTAINER_COUNT FROM dbo.EMEA_LIABILITY_REFERRAL WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability referral re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaLiabilityReferralOpen3(ByVal cancelledFlag As Boolean) As List(Of EmeaLiabilityReferralServiceRow)
            Dim result As New List(Of EmeaLiabilityReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, LIABILITY_REF, INSURED_NAME, RESERVE_AMOUNT, CONTAINER_COUNT FROM dbo.EMEA_LIABILITY_REFERRAL WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.ContainerCount = rdr.GetInt32(4)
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
