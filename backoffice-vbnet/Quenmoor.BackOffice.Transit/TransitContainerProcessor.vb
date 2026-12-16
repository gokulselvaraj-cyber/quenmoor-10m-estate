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

Namespace Quenmoor.BackOffice.Transit

    ''' <summary>Transit container record as stored by the back office.</summary>
    Public Class TransitContainerProcessorRow
        Public Property ContainerNo As String
        Public Property TransitRef As String
        Public Property NetAmount As Decimal
        Public Property ContactEmail As String
        Public Property LienFlag As Boolean
        Public Property VesselName As String
        Public Property CountryCode As String
        Public Property CargoClass As String
        Public Property GrossWeightKg As Decimal
        Public Property StatusCode As String
        Public Property DeductibleAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property CurrencyCode As String
        Public Property TaxAmount As Decimal

    End Class

    ''' <summary>
    ''' Transit container validates for the nightly close.
    ''' </summary>
    Public Class TransitContainerProcessor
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
        ''' Transit container loads for sanction screening.
        ''' </summary>
        Private Function ValidateContainerNo(ByVal rec As TransitContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContainerNo) Then
                problems.Add("Container no is required")
            ElseIf rec.ContainerNo.Length > 12 Then
                problems.Add("Container no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit container enriches for the nightly close.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit container re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As TransitContainerProcessorRow) As List(Of String)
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
        ''' Transit container approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As TransitContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit container allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As TransitContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit container enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As TransitContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit container extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit container enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As TransitContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit container allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As TransitContainerProcessorRow) As List(Of String)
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
        ''' Transit container posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As TransitContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit container screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As TransitContainerProcessorRow) As List(Of String)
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
        ''' Transit container loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As TransitContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit container screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As TransitContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit container archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As TransitContainerProcessorRow) As List(Of String)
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
        ''' Transit container validates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit container archives ahead of the audit cut-off.
        ''' </summary>
        Public Function FindTransitContainerByPeriod(ByVal contactEmail As String) As List(Of TransitContainerProcessorRow)
            Dim result As New List(Of TransitContainerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, TRANSIT_REF, NET_AMOUNT, CONTACT_EMAIL, LIEN_FLAG FROM dbo.TRANSIT_CONTAINER WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitContainerProcessorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.ContactEmail = rdr.GetString(3)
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
