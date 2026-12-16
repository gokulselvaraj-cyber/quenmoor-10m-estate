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
    Public Class LiabilityBordereauServiceRow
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
    ''' Liability bordereau flags for sanction screening.
    ''' </summary>
    Public Class LiabilityBordereauService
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
        ''' Liability bordereau recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBordereauNo(ByVal rec As LiabilityBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BordereauNo) Then
                problems.Add("Bordereau no is required")
            ElseIf rec.BordereauNo.Length > 12 Then
                problems.Add("Bordereau no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability bordereau reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability bordereau enriches for sanction screening.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As LiabilityBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2001, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability bordereau reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As LiabilityBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability bordereau screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As LiabilityBordereauServiceRow) As List(Of String)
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
        ''' Liability bordereau enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As LiabilityBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability bordereau recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As LiabilityBordereauServiceRow) As List(Of String)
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
        ''' Liability bordereau validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As LiabilityBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability bordereau extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As LiabilityBordereauServiceRow) As List(Of String)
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
        ''' Liability bordereau enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As LiabilityBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability bordereau screens for the nightly close.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As LiabilityBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability bordereau validates for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As LiabilityBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability bordereau approves before it reaches the ledger.
        ''' </summary>
        Public Function FindLiabilityBordereauByKey(ByVal reserveAmount As Decimal) As List(Of LiabilityBordereauServiceRow)
            Dim result As New List(Of LiabilityBordereauServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, LIABILITY_REF, EXPIRY_DATE, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM dbo.LIABILITY_BORDEREAU WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityBordereauServiceRow()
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
        ''' Liability bordereau reverses when the vessel changes flag.
        ''' </summary>
        Public Function FindLiabilityBordereauByBroker(ByVal remarks As String) As List(Of LiabilityBordereauServiceRow)
            Dim result As New List(Of LiabilityBordereauServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, LIABILITY_REF, EXPIRY_DATE, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM dbo.LIABILITY_BORDEREAU WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityBordereauServiceRow()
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
