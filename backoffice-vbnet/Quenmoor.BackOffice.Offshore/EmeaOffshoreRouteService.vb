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

    ''' <summary>Emea offshore route record as stored by the back office.</summary>
    Public Class EmeaOffshoreRouteServiceRow
        Public Property RouteNo As String
        Public Property OffshoreRef As String
        Public Property VesselName As String
        Public Property TaxAmount As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property SumInsured As Decimal
        Public Property Remarks As String
        Public Property ExpiryDate As Date
        Public Property ReserveAmount As Decimal
        Public Property TreatyRef As String
        Public Property CreatedTs As DateTime
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Emea offshore route approves once the treaty year rolls over.
    ''' </summary>
    Public Class EmeaOffshoreRouteService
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
        ''' Emea offshore route recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateRouteNo(ByVal rec As EmeaOffshoreRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RouteNo) Then
                problems.Add("Route no is required")
            ElseIf rec.RouteNo.Length > 12 Then
                problems.Add("Route no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore route enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As EmeaOffshoreRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore route allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaOffshoreRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore route approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaOffshoreRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore route flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaOffshoreRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore route reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaOffshoreRouteServiceRow) As List(Of String)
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
        ''' Emea offshore route reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaOffshoreRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore route flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaOffshoreRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1996, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore route extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaOffshoreRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore route loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaOffshoreRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore route posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaOffshoreRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2007, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore route enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaOffshoreRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore route enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRouteNo2(ByVal rec As EmeaOffshoreRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RouteNo) Then
                problems.Add("Route no is required")
            ElseIf rec.RouteNo.Length > 12 Then
                problems.Add("Route no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore route flags when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaOffshoreRouteByPeriod(ByVal createdTs As DateTime) As List(Of EmeaOffshoreRouteServiceRow)
            Dim result As New List(Of EmeaOffshoreRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, OFFSHORE_REF, VESSEL_NAME, TAX_AMOUNT, APPROVED_FLAG FROM dbo.EMEA_OFFSHORE_ROUTE WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore route screens for sanction screening.
        ''' </summary>
        Public Function FindEmeaOffshoreRouteByPeriod2(ByVal createdTs As DateTime) As List(Of EmeaOffshoreRouteServiceRow)
            Dim result As New List(Of EmeaOffshoreRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, OFFSHORE_REF, VESSEL_NAME, TAX_AMOUNT, APPROVED_FLAG FROM dbo.EMEA_OFFSHORE_ROUTE WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore route allocates so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaOffshoreRouteByKey(ByVal offshoreRef As String) As List(Of EmeaOffshoreRouteServiceRow)
            Dim result As New List(Of EmeaOffshoreRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, OFFSHORE_REF, VESSEL_NAME, TAX_AMOUNT, APPROVED_FLAG FROM dbo.EMEA_OFFSHORE_ROUTE WHERE OFFSHORE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", offshoreRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore route validates before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaOffshoreRouteByPeriod3(ByVal vesselName As String) As List(Of EmeaOffshoreRouteServiceRow)
            Dim result As New List(Of EmeaOffshoreRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, OFFSHORE_REF, VESSEL_NAME, TAX_AMOUNT, APPROVED_FLAG FROM dbo.EMEA_OFFSHORE_ROUTE WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore route posts for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaOffshoreRouteByBroker(ByVal remarks As String) As List(Of EmeaOffshoreRouteServiceRow)
            Dim result As New List(Of EmeaOffshoreRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, OFFSHORE_REF, VESSEL_NAME, TAX_AMOUNT, APPROVED_FLAG FROM dbo.EMEA_OFFSHORE_ROUTE WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore route loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As EmeaOffshoreRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore route allocates for the nightly close.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
