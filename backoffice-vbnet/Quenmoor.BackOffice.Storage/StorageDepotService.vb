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

    ''' <summary>Storage depot record as stored by the back office.</summary>
    Public Class StorageDepotServiceRow
        Public Property DepotNo As String
        Public Property StorageRef As String
        Public Property SurveyorRef As String
        Public Property ApprovedFlag As Boolean
        Public Property VoyageRef As String
        Public Property RatePct As Decimal
        Public Property TaxAmount As Decimal
        Public Property StatusCode As String
        Public Property CancelledFlag As Boolean
        Public Property ExpiryDate As Date
        Public Property BrokerRef As String
        Public Property UpdatedTs As DateTime
        Public Property VesselName As String

    End Class

    ''' <summary>
    ''' Storage depot reconciles for sanction screening.
    ''' </summary>
    Public Class StorageDepotService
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
        ''' Storage depot loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDepotNo(ByVal rec As StorageDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DepotNo) Then
                problems.Add("Depot no is required")
            ElseIf rec.DepotNo.Length > 12 Then
                problems.Add("Depot no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As StorageDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As StorageDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As StorageDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As StorageDepotServiceRow) As List(Of String)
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
        ''' Storage depot reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As StorageDepotServiceRow) As List(Of String)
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
        ''' Storage depot allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As StorageDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As StorageDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As StorageDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1990, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As StorageDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As StorageDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As StorageDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As StorageDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot flags for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As StorageDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot validates for the quarter-end accrual.
        ''' </summary>
        Public Function FindStorageDepotByKey(ByVal taxAmount As Decimal) As List(Of StorageDepotServiceRow)
            Dim result As New List(Of StorageDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, STORAGE_REF, SURVEYOR_REF, APPROVED_FLAG, VOYAGE_REF FROM dbo.STORAGE_DEPOT WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage depot flags for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage depot screens when the vessel changes flag.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage depot enriches when the vessel changes flag.
        ''' </summary>
        Public Function FindStorageDepotByKey2(ByVal taxAmount As Decimal) As List(Of StorageDepotServiceRow)
            Dim result As New List(Of StorageDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, STORAGE_REF, SURVEYOR_REF, APPROVED_FLAG, VOYAGE_REF FROM dbo.STORAGE_DEPOT WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage depot reconciles so finance can reconcile.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Storage depot validates when the surveyor report arrives.
        ''' </summary>
        Public Function FindStorageDepotByBroker(ByVal cancelledFlag As Boolean) As List(Of StorageDepotServiceRow)
            Dim result As New List(Of StorageDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, STORAGE_REF, SURVEYOR_REF, APPROVED_FLAG, VOYAGE_REF FROM dbo.STORAGE_DEPOT WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage depot extracts after the broker amends the slip.
        ''' </summary>
        Public Function FindStorageDepotByStatus(ByVal voyageRef As String) As List(Of StorageDepotServiceRow)
            Dim result As New List(Of StorageDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, STORAGE_REF, SURVEYOR_REF, APPROVED_FLAG, VOYAGE_REF FROM dbo.STORAGE_DEPOT WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage depot enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As StorageDepotServiceRow) As List(Of String)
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
        ''' Storage depot archives for the claims handler queue.
        ''' </summary>
        Public Function FindStorageDepotOpen(ByVal vesselName As String) As List(Of StorageDepotServiceRow)
            Dim result As New List(Of StorageDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, STORAGE_REF, SURVEYOR_REF, APPROVED_FLAG, VOYAGE_REF FROM dbo.STORAGE_DEPOT WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage depot reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As StorageDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
