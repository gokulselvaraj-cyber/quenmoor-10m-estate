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

    ''' <summary>Reinsurance vessel record as stored by the back office.</summary>
    Public Class ReinsuranceVesselRepositoryRow
        Public Property VesselNo As String
        Public Property ReinsuranceRef As String
        Public Property UpdatedTs As DateTime
        Public Property GrossAmount As Decimal
        Public Property CountryCode As String
        Public Property BrokerRef As String
        Public Property TaxAmount As Decimal
        Public Property TreatyRef As String
        Public Property RatePct As Decimal
        Public Property CreatedTs As DateTime
        Public Property SumInsured As Decimal
        Public Property CreatedBy As String
        Public Property NetAmount As Decimal

    End Class

    ''' <summary>
    ''' Reinsurance vessel validates for the claims handler queue.
    ''' </summary>
    Public Class ReinsuranceVesselRepository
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
        ''' Reinsurance vessel recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselNo(ByVal rec As ReinsuranceVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselNo) Then
                problems.Add("Vessel no is required")
            ElseIf rec.VesselNo.Length > 12 Then
                problems.Add("Vessel no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance vessel validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 12 Then
                problems.Add("Reinsurance ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance vessel loads for the nightly close.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ReinsuranceVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance vessel archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ReinsuranceVesselRepositoryRow) As List(Of String)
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
        ''' Reinsurance vessel re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As ReinsuranceVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance vessel approves for the nightly close.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ReinsuranceVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance vessel loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ReinsuranceVesselRepositoryRow) As List(Of String)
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
        ''' Reinsurance vessel approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ReinsuranceVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance vessel flags for the nightly close.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As ReinsuranceVesselRepositoryRow) As List(Of String)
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
        ''' Reinsurance vessel archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ReinsuranceVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1999, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance vessel posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ReinsuranceVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance vessel recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ReinsuranceVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance vessel validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ReinsuranceVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance vessel enriches once the treaty year rolls over.
        ''' </summary>
        Public Function FindReinsuranceVesselByKey(ByVal treatyRef As String) As List(Of ReinsuranceVesselRepositoryRow)
            Dim result As New List(Of ReinsuranceVesselRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM dbo.REINSURANCE_VESSEL WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceVesselRepositoryRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.CountryCode = rdr.GetString(4)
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
