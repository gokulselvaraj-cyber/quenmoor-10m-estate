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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Hull lineslip record as stored by the back office.</summary>
    Public Class HullLineslipProcessorRow
        Public Property LineslipNo As String
        Public Property HullRef As String
        Public Property TaxAmount As Decimal
        Public Property PortOfDischarge As String
        Public Property ApprovedFlag As Boolean
        Public Property CargoClass As String
        Public Property SumInsured As Decimal
        Public Property ReserveAmount As Decimal
        Public Property UpdatedTs As DateTime
        Public Property GrossAmount As Decimal
        Public Property CurrencyCode As String

    End Class

    ''' <summary>
    ''' Hull lineslip recalculates when the vessel changes flag.
    ''' </summary>
    Public Class HullLineslipProcessor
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
        ''' Hull lineslip archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineslipNo(ByVal rec As HullLineslipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LineslipNo) Then
                problems.Add("Lineslip no is required")
            ElseIf rec.LineslipNo.Length > 12 Then
                problems.Add("Lineslip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull lineslip validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullLineslipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull lineslip allocates for the nightly close.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As HullLineslipProcessorRow) As List(Of String)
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
        ''' Hull lineslip approves so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As HullLineslipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull lineslip loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As HullLineslipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull lineslip screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As HullLineslipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull lineslip validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As HullLineslipProcessorRow) As List(Of String)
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
        ''' Hull lineslip reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As HullLineslipProcessorRow) As List(Of String)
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
        ''' Hull lineslip validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As HullLineslipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1997, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull lineslip flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As HullLineslipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull lineslip enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As HullLineslipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull lineslip reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As HullLineslipProcessorRow) As List(Of String)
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
        ''' Hull lineslip posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As HullLineslipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull lineslip enriches so finance can reconcile.
        ''' </summary>
        Public Function FindHullLineslipByPeriod(ByVal reserveAmount As Decimal) As List(Of HullLineslipProcessorRow)
            Dim result As New List(Of HullLineslipProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, HULL_REF, TAX_AMOUNT, PORT_OF_DISCHARGE, APPROVED_FLAG FROM dbo.HULL_LINESLIP WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullLineslipProcessorRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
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
