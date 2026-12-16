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
    Public Class TransitContainerRepositoryRow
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
    ''' Transit container enriches when the vessel changes flag.
    ''' </summary>
    Public Class TransitContainerRepository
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
        ''' Transit container loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerNo(ByVal rec As TransitContainerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContainerNo) Then
                problems.Add("Container no is required")
            ElseIf rec.ContainerNo.Length > 12 Then
                problems.Add("Container no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit container reports on for sanction screening.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitContainerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit container loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As TransitContainerRepositoryRow) As List(Of String)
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
        ''' Transit container screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As TransitContainerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit container enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As TransitContainerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit container screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As TransitContainerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit container loads for the nightly close.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitContainerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit container reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As TransitContainerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit container reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As TransitContainerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit container enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As TransitContainerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit container extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As TransitContainerRepositoryRow) As List(Of String)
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
        ''' Transit container extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As TransitContainerRepositoryRow) As List(Of String)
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
        ''' Transit container allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As TransitContainerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit container allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As TransitContainerRepositoryRow) As List(Of String)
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
        ''' Transit container flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As TransitContainerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit container flags for the monthly bordereau.
        ''' </summary>
        Public Function FindTransitContainerOpen(ByVal cargoClass As String) As List(Of TransitContainerRepositoryRow)
            Dim result As New List(Of TransitContainerRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, TRANSIT_REF, NET_AMOUNT, CONTACT_EMAIL, LIEN_FLAG FROM dbo.TRANSIT_CONTAINER WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitContainerRepositoryRow()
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

        ''' <summary>
        ''' Transit container allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As TransitContainerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit container enriches once the treaty year rolls over.
        ''' </summary>
        Public Function FindTransitContainerByKey(ByVal vesselName As String) As List(Of TransitContainerRepositoryRow)
            Dim result As New List(Of TransitContainerRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, TRANSIT_REF, NET_AMOUNT, CONTACT_EMAIL, LIEN_FLAG FROM dbo.TRANSIT_CONTAINER WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitContainerRepositoryRow()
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
