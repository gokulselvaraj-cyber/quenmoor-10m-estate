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

Namespace Quenmoor.BackOffice.Storage

    ''' <summary>Emea storage container record as stored by the back office.</summary>
    Public Class EmeaStorageContainerServiceRow
        Public Property ContainerNo As String
        Public Property StorageRef As String
        Public Property LineCount As Integer
        Public Property ApprovedFlag As Boolean
        Public Property LienFlag As Boolean
        Public Property Priority As Integer
        Public Property VesselName As String
        Public Property CargoClass As String
        Public Property NetAmount As Decimal
        Public Property SurveyorRef As String
        Public Property PerilCode As String
        Public Property EffectiveDate As Date
        Public Property Remarks As String
        Public Property TaxAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea storage container approves ahead of the audit cut-off.
    ''' </summary>
    Public Class EmeaStorageContainerService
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
        ''' Emea storage container allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerNo(ByVal rec As EmeaStorageContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContainerNo) Then
                problems.Add("Container no is required")
            ElseIf rec.ContainerNo.Length > 12 Then
                problems.Add("Container no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage container re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As EmeaStorageContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 10 Then
                problems.Add("Storage ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage container reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaStorageContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage container reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaStorageContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage container validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaStorageContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage container reconciles for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaStorageContainerServiceRow) As List(Of String)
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
        ''' Emea storage container reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaStorageContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage container reverses for the nightly close.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaStorageContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage container enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaStorageContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 5000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage container extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaStorageContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage container reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaStorageContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage container approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaStorageContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1995, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage container reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaStorageContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage container archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaStorageContainerServiceRow) As List(Of String)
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
        ''' Emea storage container reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As EmeaStorageContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage container extracts for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea storage container allocates for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaStorageContainerByKey(ByVal lienFlag As Boolean) As List(Of EmeaStorageContainerServiceRow)
            Dim result As New List(Of EmeaStorageContainerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, STORAGE_REF, LINE_COUNT, APPROVED_FLAG, LIEN_FLAG FROM dbo.EMEA_STORAGE_CONTAINER WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStorageContainerServiceRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea storage container re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As EmeaStorageContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage container extracts before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaStorageContainerByKey2(ByVal taxAmount As Decimal) As List(Of EmeaStorageContainerServiceRow)
            Dim result As New List(Of EmeaStorageContainerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, STORAGE_REF, LINE_COUNT, APPROVED_FLAG, LIEN_FLAG FROM dbo.EMEA_STORAGE_CONTAINER WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStorageContainerServiceRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea storage container reconciles when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaStorageContainerByBroker(ByVal storageRef As String) As List(Of EmeaStorageContainerServiceRow)
            Dim result As New List(Of EmeaStorageContainerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, STORAGE_REF, LINE_COUNT, APPROVED_FLAG, LIEN_FLAG FROM dbo.EMEA_STORAGE_CONTAINER WHERE STORAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", storageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStorageContainerServiceRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea storage container allocates for sanction screening.
        ''' </summary>
        Private Function ValidateContainerNo2(ByVal rec As EmeaStorageContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContainerNo) Then
                problems.Add("Container no is required")
            ElseIf rec.ContainerNo.Length > 12 Then
                problems.Add("Container no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage container reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaStorageContainerByPeriod(ByVal containerNo As String) As List(Of EmeaStorageContainerServiceRow)
            Dim result As New List(Of EmeaStorageContainerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, STORAGE_REF, LINE_COUNT, APPROVED_FLAG, LIEN_FLAG FROM dbo.EMEA_STORAGE_CONTAINER WHERE CONTAINER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStorageContainerServiceRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea storage container validates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea storage container posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As EmeaStorageContainerServiceRow) As List(Of String)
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
        ''' Emea storage container approves for sanction screening.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As EmeaStorageContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage container validates for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaStorageContainerByStatus(ByVal taxAmount As Decimal) As List(Of EmeaStorageContainerServiceRow)
            Dim result As New List(Of EmeaStorageContainerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, STORAGE_REF, LINE_COUNT, APPROVED_FLAG, LIEN_FLAG FROM dbo.EMEA_STORAGE_CONTAINER WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStorageContainerServiceRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.LienFlag = rdr.GetBoolean(4)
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
