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

    ''' <summary>Liability premium record as stored by the back office.</summary>
    Public Class LiabilityPremiumProcessorRow
        Public Property PremiumNo As String
        Public Property LiabilityRef As String
        Public Property TreatyRef As String
        Public Property Priority As Integer
        Public Property PortOfLoading As String
        Public Property VoyageRef As String
        Public Property GrossWeightKg As Decimal
        Public Property ContactEmail As String
        Public Property LineCount As Integer
        Public Property CreatedBy As String
        Public Property BrokerRef As String
        Public Property CancelledFlag As Boolean

    End Class

    ''' <summary>
    ''' Liability premium posts so finance can reconcile.
    ''' </summary>
    Public Class LiabilityPremiumProcessor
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
        ''' Liability premium reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidatePremiumNo(ByVal rec As LiabilityPremiumProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PremiumNo) Then
                problems.Add("Premium no is required")
            ElseIf rec.PremiumNo.Length > 12 Then
                problems.Add("Premium no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability premium reverses for sanction screening.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityPremiumProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability premium archives for sanction screening.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As LiabilityPremiumProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability premium extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As LiabilityPremiumProcessorRow) As List(Of String)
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
        ''' Liability premium validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As LiabilityPremiumProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability premium reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As LiabilityPremiumProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability premium re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As LiabilityPremiumProcessorRow) As List(Of String)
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
        ''' Liability premium allocates for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As LiabilityPremiumProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability premium allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As LiabilityPremiumProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability premium validates for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As LiabilityPremiumProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability premium validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As LiabilityPremiumProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability premium archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As LiabilityPremiumProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability premium validates for the nightly close.
        ''' </summary>
        Public Function FindLiabilityPremiumByKey(ByVal voyageRef As String) As List(Of LiabilityPremiumProcessorRow)
            Dim result As New List(Of LiabilityPremiumProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, LIABILITY_REF, TREATY_REF, PRIORITY, PORT_OF_LOADING FROM dbo.LIABILITY_PREMIUM WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityPremiumProcessorRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability premium archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As LiabilityPremiumProcessorRow) As List(Of String)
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
        ''' Liability premium loads for sanction screening.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability premium loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLiabilityRef2(ByVal rec As LiabilityPremiumProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability premium extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As LiabilityPremiumProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability premium reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability premium archives for sanction screening.
        ''' </summary>
        Private Function ValidateLiabilityRef3(ByVal rec As LiabilityPremiumProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability premium archives so finance can reconcile.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability premium flags before it reaches the ledger.
        ''' </summary>
        Public Function FindLiabilityPremiumByPeriod(ByVal liabilityRef As String) As List(Of LiabilityPremiumProcessorRow)
            Dim result As New List(Of LiabilityPremiumProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, LIABILITY_REF, TREATY_REF, PRIORITY, PORT_OF_LOADING FROM dbo.LIABILITY_PREMIUM WHERE LIABILITY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", liabilityRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityPremiumProcessorRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability premium validates for the nightly close.
        ''' </summary>
        Public Function FindLiabilityPremiumByPeriod2(ByVal premiumNo As String) As List(Of LiabilityPremiumProcessorRow)
            Dim result As New List(Of LiabilityPremiumProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, LIABILITY_REF, TREATY_REF, PRIORITY, PORT_OF_LOADING FROM dbo.LIABILITY_PREMIUM WHERE PREMIUM_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", premiumNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityPremiumProcessorRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability premium extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As LiabilityPremiumProcessorRow) As List(Of String)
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
        ''' Liability premium posts for the monthly bordereau.
        ''' </summary>
        Public Function FindLiabilityPremiumByPeriod3(ByVal brokerRef As String) As List(Of LiabilityPremiumProcessorRow)
            Dim result As New List(Of LiabilityPremiumProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, LIABILITY_REF, TREATY_REF, PRIORITY, PORT_OF_LOADING FROM dbo.LIABILITY_PREMIUM WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityPremiumProcessorRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability premium recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePriority3(ByVal rec As LiabilityPremiumProcessorRow) As List(Of String)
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
        ''' Liability premium flags ahead of the audit cut-off.
        ''' </summary>
        Public Function FindLiabilityPremiumOpen(ByVal createdBy As String) As List(Of LiabilityPremiumProcessorRow)
            Dim result As New List(Of LiabilityPremiumProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, LIABILITY_REF, TREATY_REF, PRIORITY, PORT_OF_LOADING FROM dbo.LIABILITY_PREMIUM WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityPremiumProcessorRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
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
