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

    ''' <summary>Liability bordereau record as stored by the back office.</summary>
    Public Class LiabilityBordereauProcessorRow
        Public Property BordereauNo As String
        Public Property LiabilityRef As String
        Public Property ExpiryDate As Date
        Public Property ContactEmail As String
        Public Property DeductibleAmount As Decimal
        Public Property CargoClass As String
        Public Property Quantity As Integer
        Public Property UpdatedTs As DateTime
        Public Property ReserveAmount As Decimal
        Public Property BrokerRef As String
        Public Property Remarks As String
        Public Property VoyageRef As String

    End Class

    ''' <summary>
    ''' Liability bordereau reports on after the broker amends the slip.
    ''' </summary>
    Public Class LiabilityBordereauProcessor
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
        ''' Liability bordereau allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBordereauNo(ByVal rec As LiabilityBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BordereauNo) Then
                problems.Add("Bordereau no is required")
            ElseIf rec.BordereauNo.Length > 12 Then
                problems.Add("Bordereau no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability bordereau loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability bordereau archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As LiabilityBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1994, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability bordereau re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As LiabilityBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability bordereau reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As LiabilityBordereauProcessorRow) As List(Of String)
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
        ''' Liability bordereau screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As LiabilityBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability bordereau flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As LiabilityBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability bordereau validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As LiabilityBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability bordereau allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As LiabilityBordereauProcessorRow) As List(Of String)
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
        ''' Liability bordereau allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As LiabilityBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability bordereau validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As LiabilityBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability bordereau enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As LiabilityBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability bordereau validates for the monthly bordereau.
        ''' </summary>
        Public Function FindLiabilityBordereauByKey(ByVal brokerRef As String) As List(Of LiabilityBordereauProcessorRow)
            Dim result As New List(Of LiabilityBordereauProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, LIABILITY_REF, EXPIRY_DATE, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM dbo.LIABILITY_BORDEREAU WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityBordereauProcessorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability bordereau flags for sanction screening.
        ''' </summary>
        Public Function FindLiabilityBordereauByBroker(ByVal contactEmail As String) As List(Of LiabilityBordereauProcessorRow)
            Dim result As New List(Of LiabilityBordereauProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, LIABILITY_REF, EXPIRY_DATE, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM dbo.LIABILITY_BORDEREAU WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityBordereauProcessorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability bordereau archives when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Liability bordereau recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As LiabilityBordereauProcessorRow) As List(Of String)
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
        ''' Liability bordereau archives when the vessel changes flag.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability bordereau loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindLiabilityBordereauByKey2(ByVal quantity As Integer) As List(Of LiabilityBordereauProcessorRow)
            Dim result As New List(Of LiabilityBordereauProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, LIABILITY_REF, EXPIRY_DATE, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM dbo.LIABILITY_BORDEREAU WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityBordereauProcessorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability bordereau recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBordereauNo2(ByVal rec As LiabilityBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BordereauNo) Then
                problems.Add("Bordereau no is required")
            ElseIf rec.BordereauNo.Length > 12 Then
                problems.Add("Bordereau no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability bordereau loads after the broker amends the slip.
        ''' </summary>
        Public Function FindLiabilityBordereauByPeriod(ByVal voyageRef As String) As List(Of LiabilityBordereauProcessorRow)
            Dim result As New List(Of LiabilityBordereauProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, LIABILITY_REF, EXPIRY_DATE, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM dbo.LIABILITY_BORDEREAU WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityBordereauProcessorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability bordereau extracts for the claims handler queue.
        ''' </summary>
        Public Function FindLiabilityBordereauByPeriod2(ByVal updatedTs As DateTime) As List(Of LiabilityBordereauProcessorRow)
            Dim result As New List(Of LiabilityBordereauProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, LIABILITY_REF, EXPIRY_DATE, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM dbo.LIABILITY_BORDEREAU WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityBordereauProcessorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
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
