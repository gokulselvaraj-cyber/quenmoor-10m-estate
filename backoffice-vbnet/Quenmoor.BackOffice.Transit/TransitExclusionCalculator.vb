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

    ''' <summary>Transit exclusion record as stored by the back office.</summary>
    Public Class TransitExclusionCalculatorRow
        Public Property ExclusionNo As String
        Public Property TransitRef As String
        Public Property StatusCode As String
        Public Property Quantity As Integer
        Public Property DeductibleAmount As Decimal
        Public Property CreatedBy As String
        Public Property ContactEmail As String
        Public Property SettlementDate As Date
        Public Property TreatyRef As String
        Public Property Priority As Integer
        Public Property NetAmount As Decimal
        Public Property PerilCode As String

    End Class

    ''' <summary>
    ''' Transit exclusion loads for the quarter-end accrual.
    ''' </summary>
    Public Class TransitExclusionCalculator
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
        ''' Transit exclusion recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExclusionNo(ByVal rec As TransitExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exclusion archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 12 Then
                problems.Add("Transit ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exclusion loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As TransitExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exclusion reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As TransitExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exclusion re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As TransitExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exclusion allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As TransitExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exclusion validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As TransitExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exclusion flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As TransitExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2006, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exclusion approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As TransitExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exclusion validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exclusion screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As TransitExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exclusion archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As TransitExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exclusion enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExclusionNo2(ByVal rec As TransitExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exclusion validates for sanction screening.
        ''' </summary>
        Public Function FindTransitExclusionByPeriod(ByVal priority As Integer) As List(Of TransitExclusionCalculatorRow)
            Dim result As New List(Of TransitExclusionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM dbo.TRANSIT_EXCLUSION WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitExclusionCalculatorRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit exclusion reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As TransitExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exclusion archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As TransitExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
