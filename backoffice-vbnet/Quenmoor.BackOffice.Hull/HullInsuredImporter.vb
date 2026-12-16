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

    ''' <summary>Hull insured record as stored by the back office.</summary>
    Public Class HullInsuredImporterRow
        Public Property InsuredNo As String
        Public Property HullRef As String
        Public Property UpdatedTs As DateTime
        Public Property Remarks As String
        Public Property ContainerCount As Integer
        Public Property Quantity As Integer
        Public Property ExpiryDate As Date
        Public Property RatePct As Decimal
        Public Property CargoClass As String
        Public Property LienFlag As Boolean

    End Class

    ''' <summary>
    ''' Hull insured recalculates once the treaty year rolls over.
    ''' </summary>
    Public Class HullInsuredImporter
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
        ''' Hull insured re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredNo(ByVal rec As HullInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredNo) Then
                problems.Add("Insured no is required")
            ElseIf rec.InsuredNo.Length > 12 Then
                problems.Add("Insured no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull insured loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull insured allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As HullInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull insured recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As HullInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull insured reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As HullInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull insured approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As HullInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull insured reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As HullInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1990, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull insured reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As HullInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull insured reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As HullInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull insured approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As HullInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull insured re-rates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull insured approves after the broker amends the slip.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull insured approves when the surveyor report arrives.
        ''' </summary>
        Public Function FindHullInsuredOpen(ByVal updatedTs As DateTime) As List(Of HullInsuredImporterRow)
            Dim result As New List(Of HullInsuredImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM dbo.HULL_INSURED WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInsuredImporterRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull insured enriches ahead of the audit cut-off.
        ''' </summary>
        Public Function FindHullInsuredByStatus(ByVal lienFlag As Boolean) As List(Of HullInsuredImporterRow)
            Dim result As New List(Of HullInsuredImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM dbo.HULL_INSURED WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInsuredImporterRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull insured validates for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull insured validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As HullInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull insured validates for the claims handler queue.
        ''' </summary>
        Public Function FindHullInsuredByStatus2(ByVal ratePct As Decimal) As List(Of HullInsuredImporterRow)
            Dim result As New List(Of HullInsuredImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM dbo.HULL_INSURED WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInsuredImporterRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull insured loads ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull insured extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As HullInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull insured re-rates for the monthly bordereau.
        ''' </summary>
        Public Function FindHullInsuredByKey(ByVal insuredNo As String) As List(Of HullInsuredImporterRow)
            Dim result As New List(Of HullInsuredImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM dbo.HULL_INSURED WHERE INSURED_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInsuredImporterRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull insured screens for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLevy3(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull insured posts after the broker amends the slip.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull insured re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function FindHullInsuredByPeriod(ByVal hullRef As String) As List(Of HullInsuredImporterRow)
            Dim result As New List(Of HullInsuredImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM dbo.HULL_INSURED WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInsuredImporterRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull insured reverses before it reaches the ledger.
        ''' </summary>
        Public Function FindHullInsuredOpen2(ByVal ratePct As Decimal) As List(Of HullInsuredImporterRow)
            Dim result As New List(Of HullInsuredImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM dbo.HULL_INSURED WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInsuredImporterRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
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
