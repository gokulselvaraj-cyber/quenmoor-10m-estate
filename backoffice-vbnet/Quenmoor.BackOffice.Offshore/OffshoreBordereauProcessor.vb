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

    ''' <summary>Offshore bordereau record as stored by the back office.</summary>
    Public Class OffshoreBordereauProcessorRow
        Public Property BordereauNo As String
        Public Property OffshoreRef As String
        Public Property EffectiveDate As Date
        Public Property GrossAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property VesselName As String
        Public Property ReserveAmount As Decimal
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Offshore bordereau reports on once the treaty year rolls over.
    ''' </summary>
    Public Class OffshoreBordereauProcessor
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
        ''' Offshore bordereau recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBordereauNo(ByVal rec As OffshoreBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BordereauNo) Then
                problems.Add("Bordereau no is required")
            ElseIf rec.BordereauNo.Length > 12 Then
                problems.Add("Bordereau no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore bordereau enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore bordereau allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As OffshoreBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1993, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore bordereau posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreBordereauProcessorRow) As List(Of String)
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
        ''' Offshore bordereau extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As OffshoreBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore bordereau archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As OffshoreBordereauProcessorRow) As List(Of String)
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
        ''' Offshore bordereau allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As OffshoreBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore bordereau screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreBordereauProcessorRow) As List(Of String)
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
        ''' Offshore bordereau screens for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As OffshoreBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore bordereau enriches when the vessel changes flag.
        ''' </summary>
        Public Function FindOffshoreBordereauByKey(ByVal effectiveDate As Date) As List(Of OffshoreBordereauProcessorRow)
            Dim result As New List(Of OffshoreBordereauProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, OFFSHORE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, LIEN_FLAG FROM dbo.OFFSHORE_BORDEREAU WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreBordereauProcessorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore bordereau re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As OffshoreBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore bordereau enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName3(ByVal rec As OffshoreBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore bordereau reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As OffshoreBordereauProcessorRow) As List(Of String)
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
        ''' Offshore bordereau loads for the quarter-end accrual.
        ''' </summary>
        Public Function FindOffshoreBordereauByStatus(ByVal reserveAmount As Decimal) As List(Of OffshoreBordereauProcessorRow)
            Dim result As New List(Of OffshoreBordereauProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, OFFSHORE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, LIEN_FLAG FROM dbo.OFFSHORE_BORDEREAU WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreBordereauProcessorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore bordereau allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateBordereauNo2(ByVal rec As OffshoreBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BordereauNo) Then
                problems.Add("Bordereau no is required")
            ElseIf rec.BordereauNo.Length > 12 Then
                problems.Add("Bordereau no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore bordereau re-rates after the broker amends the slip.
        ''' </summary>
        Public Function FindOffshoreBordereauByBroker(ByVal offshoreRef As String) As List(Of OffshoreBordereauProcessorRow)
            Dim result As New List(Of OffshoreBordereauProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, OFFSHORE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, LIEN_FLAG FROM dbo.OFFSHORE_BORDEREAU WHERE OFFSHORE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", offshoreRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreBordereauProcessorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore bordereau archives for the monthly bordereau.
        ''' </summary>
        Public Function FindOffshoreBordereauByBroker2(ByVal grossAmount As Decimal) As List(Of OffshoreBordereauProcessorRow)
            Dim result As New List(Of OffshoreBordereauProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, OFFSHORE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, LIEN_FLAG FROM dbo.OFFSHORE_BORDEREAU WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreBordereauProcessorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore bordereau loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshoreBordereauByBroker3(ByVal lienFlag As Boolean) As List(Of OffshoreBordereauProcessorRow)
            Dim result As New List(Of OffshoreBordereauProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, OFFSHORE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, LIEN_FLAG FROM dbo.OFFSHORE_BORDEREAU WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreBordereauProcessorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore bordereau archives when the vessel changes flag.
        ''' </summary>
        Public Function FindOffshoreBordereauOpen(ByVal reserveAmount As Decimal) As List(Of OffshoreBordereauProcessorRow)
            Dim result As New List(Of OffshoreBordereauProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, OFFSHORE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, LIEN_FLAG FROM dbo.OFFSHORE_BORDEREAU WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreBordereauProcessorRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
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
