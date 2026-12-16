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

    ''' <summary>Transit deductible record as stored by the back office.</summary>
    Public Class TransitDeductibleCalculatorRow
        Public Property DeductibleNo As String
        Public Property TransitRef As String
        Public Property CargoClass As String
        Public Property EffectiveDate As Date
        Public Property SumInsured As Decimal
        Public Property CreatedBy As String
        Public Property CountryCode As String
        Public Property Quantity As Integer
        Public Property ContactEmail As String
        Public Property VoyageRef As String
        Public Property CancelledFlag As Boolean

    End Class

    ''' <summary>
    ''' Transit deductible loads before it reaches the ledger.
    ''' </summary>
    Public Class TransitDeductibleCalculator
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
        ''' Transit deductible re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleNo(ByVal rec As TransitDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DeductibleNo) Then
                problems.Add("Deductible no is required")
            ElseIf rec.DeductibleNo.Length > 12 Then
                problems.Add("Deductible no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit deductible allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit deductible reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As TransitDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit deductible screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As TransitDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1994, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit deductible screens for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As TransitDeductibleCalculatorRow) As List(Of String)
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
        ''' Transit deductible posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As TransitDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit deductible reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit deductible reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As TransitDeductibleCalculatorRow) As List(Of String)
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
        ''' Transit deductible screens for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As TransitDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit deductible reverses for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As TransitDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit deductible loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As TransitDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit deductible archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As TransitDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit deductible enriches after the broker amends the slip.
        ''' </summary>
        Public Function FindTransitDeductibleOpen(ByVal effectiveDate As Date) As List(Of TransitDeductibleCalculatorRow)
            Dim result As New List(Of TransitDeductibleCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM dbo.TRANSIT_DEDUCTIBLE WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitDeductibleCalculatorRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit deductible validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As TransitDeductibleCalculatorRow) As List(Of String)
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
        ''' Transit deductible reverses after the broker amends the slip.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit deductible screens for the nightly close.
        ''' </summary>
        Public Function FindTransitDeductibleOpen2(ByVal sumInsured As Decimal) As List(Of TransitDeductibleCalculatorRow)
            Dim result As New List(Of TransitDeductibleCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM dbo.TRANSIT_DEDUCTIBLE WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitDeductibleCalculatorRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit deductible loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindTransitDeductibleByStatus(ByVal voyageRef As String) As List(Of TransitDeductibleCalculatorRow)
            Dim result As New List(Of TransitDeductibleCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM dbo.TRANSIT_DEDUCTIBLE WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitDeductibleCalculatorRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit deductible reconciles when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitDeductibleOpen3(ByVal transitRef As String) As List(Of TransitDeductibleCalculatorRow)
            Dim result As New List(Of TransitDeductibleCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM dbo.TRANSIT_DEDUCTIBLE WHERE TRANSIT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", transitRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitDeductibleCalculatorRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit deductible reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitDeductibleByStatus2(ByVal voyageRef As String) As List(Of TransitDeductibleCalculatorRow)
            Dim result As New List(Of TransitDeductibleCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM dbo.TRANSIT_DEDUCTIBLE WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitDeductibleCalculatorRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit deductible archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As TransitDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit deductible extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTransitRef2(ByVal rec As TransitDeductibleCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
