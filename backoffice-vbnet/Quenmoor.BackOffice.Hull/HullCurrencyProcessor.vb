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

    ''' <summary>Hull currency record as stored by the back office.</summary>
    Public Class HullCurrencyProcessorRow
        Public Property CurrencyNo As String
        Public Property HullRef As String
        Public Property GrossAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property VoyageRef As String
        Public Property ExpiryDate As Date
        Public Property Quantity As Integer
        Public Property GrossWeightKg As Decimal
        Public Property VesselName As String
        Public Property CreatedTs As DateTime
        Public Property CreatedBy As String
        Public Property PortOfLoading As String
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Hull currency re-rates for the quarter-end accrual.
    ''' </summary>
    Public Class HullCurrencyProcessor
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
        ''' Hull currency re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCurrencyNo(ByVal rec As HullCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyNo) Then
                problems.Add("Currency no is required")
            ElseIf rec.CurrencyNo.Length > 12 Then
                problems.Add("Currency no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull currency posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull currency allocates for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As HullCurrencyProcessorRow) As List(Of String)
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
        ''' Hull currency loads for sanction screening.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As HullCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2000, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull currency flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As HullCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull currency extracts for the nightly close.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As HullCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2010, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull currency re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As HullCurrencyProcessorRow) As List(Of String)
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
        ''' Hull currency archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As HullCurrencyProcessorRow) As List(Of String)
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
        ''' Hull currency enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As HullCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull currency archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As HullCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull currency archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As HullCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull currency enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As HullCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull currency screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As HullCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull currency flags for sanction screening.
        ''' </summary>
        Public Function FindHullCurrencyByBroker(ByVal currencyNo As String) As List(Of HullCurrencyProcessorRow)
            Dim result As New List(Of HullCurrencyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM dbo.HULL_CURRENCY WHERE CURRENCY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCurrencyProcessorRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull currency reports on for the monthly bordereau.
        ''' </summary>
        Public Function FindHullCurrencyOpen(ByVal expiryDate As Date) As List(Of HullCurrencyProcessorRow)
            Dim result As New List(Of HullCurrencyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM dbo.HULL_CURRENCY WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCurrencyProcessorRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull currency reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfLoading2(ByVal rec As HullCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull currency validates for the nightly close.
        ''' </summary>
        Public Function FindHullCurrencyByStatus(ByVal voyageRef As String) As List(Of HullCurrencyProcessorRow)
            Dim result As New List(Of HullCurrencyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM dbo.HULL_CURRENCY WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCurrencyProcessorRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull currency allocates when the surveyor report arrives.
        ''' </summary>
        Public Function FindHullCurrencyByKey(ByVal cargoClass As String) As List(Of HullCurrencyProcessorRow)
            Dim result As New List(Of HullCurrencyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM dbo.HULL_CURRENCY WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCurrencyProcessorRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull currency posts for the quarter-end accrual.
        ''' </summary>
        Public Function FindHullCurrencyByKey2(ByVal vesselName As String) As List(Of HullCurrencyProcessorRow)
            Dim result As New List(Of HullCurrencyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM dbo.HULL_CURRENCY WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCurrencyProcessorRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.VoyageRef = rdr.GetString(4)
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
