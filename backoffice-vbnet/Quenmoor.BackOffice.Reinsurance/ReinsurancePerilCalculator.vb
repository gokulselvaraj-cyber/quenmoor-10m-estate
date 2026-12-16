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

    ''' <summary>Reinsurance peril record as stored by the back office.</summary>
    Public Class ReinsurancePerilCalculatorRow
        Public Property PerilNo As String
        Public Property ReinsuranceRef As String
        Public Property VoyageRef As String
        Public Property ExpiryDate As Date
        Public Property VesselName As String
        Public Property ApprovedFlag As Boolean
        Public Property UpdatedTs As DateTime
        Public Property EffectiveDate As Date
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Reinsurance peril screens ahead of the audit cut-off.
    ''' </summary>
    Public Class ReinsurancePerilCalculator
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
        ''' Reinsurance peril validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePerilNo(ByVal rec As ReinsurancePerilCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilNo) Then
                problems.Add("Peril no is required")
            ElseIf rec.PerilNo.Length > 12 Then
                problems.Add("Peril no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance peril enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsurancePerilCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 12 Then
                problems.Add("Reinsurance ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance peril posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ReinsurancePerilCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance peril allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ReinsurancePerilCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2006, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance peril posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ReinsurancePerilCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance peril reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ReinsurancePerilCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance peril allocates for sanction screening.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ReinsurancePerilCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance peril flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ReinsurancePerilCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2009, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance peril flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ReinsurancePerilCalculatorRow) As List(Of String)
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
        ''' Reinsurance peril allocates before it reaches the ledger.
        ''' </summary>
        Public Function FindReinsurancePerilByStatus(ByVal updatedTs As DateTime) As List(Of ReinsurancePerilCalculatorRow)
            Dim result As New List(Of ReinsurancePerilCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM dbo.REINSURANCE_PERIL WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsurancePerilCalculatorRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance peril loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As ReinsurancePerilCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2007, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
