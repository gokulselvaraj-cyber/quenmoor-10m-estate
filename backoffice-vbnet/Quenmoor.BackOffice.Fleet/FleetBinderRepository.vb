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

Namespace Quenmoor.BackOffice.Fleet

    ''' <summary>Fleet binder record as stored by the back office.</summary>
    Public Class FleetBinderRepositoryRow
        Public Property BinderNo As String
        Public Property FleetRef As String
        Public Property Quantity As Integer
        Public Property SettlementDate As Date
        Public Property SumInsured As Decimal
        Public Property BrokerRef As String
        Public Property LineCount As Integer
        Public Property DeductibleAmount As Decimal
        Public Property VoyageRef As String
        Public Property TaxAmount As Decimal

    End Class

    ''' <summary>
    ''' Fleet binder reverses when the surveyor report arrives.
    ''' </summary>
    Public Class FleetBinderRepository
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
        ''' Fleet binder recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateBinderNo(ByVal rec As FleetBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BinderNo) Then
                problems.Add("Binder no is required")
            ElseIf rec.BinderNo.Length > 12 Then
                problems.Add("Binder no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet binder reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet binder allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As FleetBinderRepositoryRow) As List(Of String)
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
        ''' Fleet binder enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As FleetBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2009, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet binder reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As FleetBinderRepositoryRow) As List(Of String)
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
        ''' Fleet binder extracts for sanction screening.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As FleetBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet binder loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As FleetBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet binder flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As FleetBinderRepositoryRow) As List(Of String)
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
        ''' Fleet binder recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As FleetBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet binder reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As FleetBinderRepositoryRow) As List(Of String)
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
        ''' Fleet binder extracts after the broker amends the slip.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet binder screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBinderNo2(ByVal rec As FleetBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BinderNo) Then
                problems.Add("Binder no is required")
            ElseIf rec.BinderNo.Length > 12 Then
                problems.Add("Binder no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet binder reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As FleetBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet binder screens before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetBinderByKey(ByVal binderNo As String) As List(Of FleetBinderRepositoryRow)
            Dim result As New List(Of FleetBinderRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM dbo.FLEET_BINDER WHERE BINDER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", binderNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetBinderRepositoryRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.SumInsured = rdr.GetDecimal(4)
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
