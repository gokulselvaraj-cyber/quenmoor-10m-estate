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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Offshore vessel record as stored by the back office.</summary>
    Public Class OffshoreVesselRepositoryRow
        Public Property VesselNo As String
        Public Property OffshoreRef As String
        Public Property CreatedBy As String
        Public Property ApprovedFlag As Boolean
        Public Property SettlementDate As Date
        Public Property PerilCode As String
        Public Property UpdatedTs As DateTime
        Public Property DeductibleAmount As Decimal
        Public Property CreatedTs As DateTime
        Public Property VoyageRef As String

    End Class

    ''' <summary>
    ''' Offshore vessel screens when the vessel changes flag.
    ''' </summary>
    Public Class OffshoreVesselRepository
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
        ''' Offshore vessel archives for sanction screening.
        ''' </summary>
        Private Function ValidateVesselNo(ByVal rec As OffshoreVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselNo) Then
                problems.Add("Vessel no is required")
            ElseIf rec.VesselNo.Length > 12 Then
                problems.Add("Vessel no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore vessel screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore vessel approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As OffshoreVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore vessel re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshoreVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore vessel posts for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As OffshoreVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2001, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore vessel recalculates for sanction screening.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As OffshoreVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore vessel archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As OffshoreVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2009, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore vessel flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As OffshoreVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore vessel enriches for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As OffshoreVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2004, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore vessel extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As OffshoreVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore vessel screens for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreVesselOpen(ByVal createdTs As DateTime) As List(Of OffshoreVesselRepositoryRow)
            Dim result As New List(Of OffshoreVesselRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM dbo.OFFSHORE_VESSEL WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreVesselRepositoryRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore vessel allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As OffshoreVesselRepositoryRow) As List(Of String)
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
        ''' Offshore vessel loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshoreVesselByPeriod(ByVal perilCode As String) As List(Of OffshoreVesselRepositoryRow)
            Dim result As New List(Of OffshoreVesselRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM dbo.OFFSHORE_VESSEL WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreVesselRepositoryRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore vessel extracts for the monthly bordereau.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore vessel recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount3(ByVal rec As OffshoreVesselRepositoryRow) As List(Of String)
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
        ''' Offshore vessel allocates once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshoreVesselByPeriod2(ByVal updatedTs As DateTime) As List(Of OffshoreVesselRepositoryRow)
            Dim result As New List(Of OffshoreVesselRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM dbo.OFFSHORE_VESSEL WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreVesselRepositoryRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore vessel reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As OffshoreVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2004, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
