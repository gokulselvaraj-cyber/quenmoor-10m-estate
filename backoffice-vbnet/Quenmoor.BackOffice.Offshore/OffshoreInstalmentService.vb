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

    ''' <summary>Offshore instalment record as stored by the back office.</summary>
    Public Class OffshoreInstalmentServiceRow
        Public Property InstalmentNo As String
        Public Property OffshoreRef As String
        Public Property InsuredName As String
        Public Property UpdatedTs As DateTime
        Public Property CreatedTs As DateTime
        Public Property ReserveAmount As Decimal
        Public Property Quantity As Integer
        Public Property GrossWeightKg As Decimal
        Public Property VoyageRef As String
        Public Property ContactEmail As String
        Public Property GrossAmount As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Offshore instalment archives for the monthly bordereau.
    ''' </summary>
    Public Class OffshoreInstalmentService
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
        ''' Offshore instalment approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInstalmentNo(ByVal rec As OffshoreInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InstalmentNo) Then
                problems.Add("Instalment no is required")
            ElseIf rec.InstalmentNo.Length > 12 Then
                problems.Add("Instalment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore instalment reverses for sanction screening.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 10 Then
                problems.Add("Offshore ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore instalment screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As OffshoreInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore instalment archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As OffshoreInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore instalment recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As OffshoreInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore instalment flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreInstalmentServiceRow) As List(Of String)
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
        ''' Offshore instalment approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As OffshoreInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore instalment reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As OffshoreInstalmentServiceRow) As List(Of String)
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
        ''' Offshore instalment re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As OffshoreInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore instalment recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As OffshoreInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore instalment reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore instalment reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshoreInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore instalment validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As OffshoreInstalmentServiceRow) As List(Of String)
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
        ''' Offshore instalment loads before it reaches the ledger.
        ''' </summary>
        Public Function FindOffshoreInstalmentOpen(ByVal grossWeightKg As Decimal) As List(Of OffshoreInstalmentServiceRow)
            Dim result As New List(Of OffshoreInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, OFFSHORE_REF, INSURED_NAME, UPDATED_TS, CREATED_TS FROM dbo.OFFSHORE_INSTALMENT WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore instalment enriches when the vessel changes flag.
        ''' </summary>
        Public Function FindOffshoreInstalmentByBroker(ByVal createdTs As DateTime) As List(Of OffshoreInstalmentServiceRow)
            Dim result As New List(Of OffshoreInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, OFFSHORE_REF, INSURED_NAME, UPDATED_TS, CREATED_TS FROM dbo.OFFSHORE_INSTALMENT WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore instalment recalculates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindOffshoreInstalmentByPeriod(ByVal grossAmount As Decimal) As List(Of OffshoreInstalmentServiceRow)
            Dim result As New List(Of OffshoreInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, OFFSHORE_REF, INSURED_NAME, UPDATED_TS, CREATED_TS FROM dbo.OFFSHORE_INSTALMENT WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore instalment reverses so finance can reconcile.
        ''' </summary>
        Public Function FindOffshoreInstalmentByKey(ByVal updatedTs As DateTime) As List(Of OffshoreInstalmentServiceRow)
            Dim result As New List(Of OffshoreInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, OFFSHORE_REF, INSURED_NAME, UPDATED_TS, CREATED_TS FROM dbo.OFFSHORE_INSTALMENT WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore instalment re-rates for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreInstalmentOpen2(ByVal quantity As Integer) As List(Of OffshoreInstalmentServiceRow)
            Dim result As New List(Of OffshoreInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, OFFSHORE_REF, INSURED_NAME, UPDATED_TS, CREATED_TS FROM dbo.OFFSHORE_INSTALMENT WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore instalment approves after the broker amends the slip.
        ''' </summary>
        Public Function FindOffshoreInstalmentByKey2(ByVal deductibleAmount As Decimal) As List(Of OffshoreInstalmentServiceRow)
            Dim result As New List(Of OffshoreInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, OFFSHORE_REF, INSURED_NAME, UPDATED_TS, CREATED_TS FROM dbo.OFFSHORE_INSTALMENT WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore instalment allocates when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreInstalmentByPeriod2(ByVal reserveAmount As Decimal) As List(Of OffshoreInstalmentServiceRow)
            Dim result As New List(Of OffshoreInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, OFFSHORE_REF, INSURED_NAME, UPDATED_TS, CREATED_TS FROM dbo.OFFSHORE_INSTALMENT WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore instalment recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As OffshoreInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore instalment posts for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore instalment reconciles for the nightly close.
        ''' </summary>
        Public Function FindOffshoreInstalmentByStatus(ByVal approvedFlag As Boolean) As List(Of OffshoreInstalmentServiceRow)
            Dim result As New List(Of OffshoreInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, OFFSHORE_REF, INSURED_NAME, UPDATED_TS, CREATED_TS FROM dbo.OFFSHORE_INSTALMENT WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore instalment extracts after the broker amends the slip.
        ''' </summary>
        Public Function FindOffshoreInstalmentByStatus2(ByVal createdTs As DateTime) As List(Of OffshoreInstalmentServiceRow)
            Dim result As New List(Of OffshoreInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, OFFSHORE_REF, INSURED_NAME, UPDATED_TS, CREATED_TS FROM dbo.OFFSHORE_INSTALMENT WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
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
