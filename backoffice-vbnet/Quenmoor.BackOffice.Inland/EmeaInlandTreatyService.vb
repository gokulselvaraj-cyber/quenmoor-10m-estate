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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Emea inland treaty record as stored by the back office.</summary>
    Public Class EmeaInlandTreatyServiceRow
        Public Property TreatyNo As String
        Public Property InlandRef As String
        Public Property StatusCode As String
        Public Property CountryCode As String
        Public Property LienFlag As Boolean
        Public Property ContactEmail As String
        Public Property Quantity As Integer
        Public Property CancelledFlag As Boolean
        Public Property EffectiveDate As Date
        Public Property DeductibleAmount As Decimal
        Public Property CreatedTs As DateTime
        Public Property NetAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea inland treaty screens when the surveyor report arrives.
    ''' </summary>
    Public Class EmeaInlandTreatyService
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
        ''' Emea inland treaty screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateTreatyNo(ByVal rec As EmeaInlandTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyNo) Then
                problems.Add("Treaty no is required")
            ElseIf rec.TreatyNo.Length > 12 Then
                problems.Add("Treaty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland treaty reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As EmeaInlandTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland treaty loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaInlandTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland treaty posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaInlandTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland treaty reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaInlandTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland treaty enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaInlandTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland treaty loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaInlandTreatyServiceRow) As List(Of String)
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
        ''' Emea inland treaty validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaInlandTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland treaty enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaInlandTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1994, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland treaty validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaInlandTreatyServiceRow) As List(Of String)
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
        ''' Emea inland treaty reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaInlandTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland treaty screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaInlandTreatyServiceRow) As List(Of String)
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
        ''' Emea inland treaty archives when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea inland treaty reverses after the broker amends the slip.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea inland treaty reconciles for the monthly bordereau.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea inland treaty enriches for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaInlandTreatyByKey(ByVal statusCode As String) As List(Of EmeaInlandTreatyServiceRow)
            Dim result As New List(Of EmeaInlandTreatyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, INLAND_REF, STATUS_CODE, COUNTRY_CODE, LIEN_FLAG FROM dbo.EMEA_INLAND_TREATY WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandTreatyServiceRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland treaty enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As EmeaInlandTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland treaty loads so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaInlandTreatyByStatus(ByVal inlandRef As String) As List(Of EmeaInlandTreatyServiceRow)
            Dim result As New List(Of EmeaInlandTreatyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, INLAND_REF, STATUS_CODE, COUNTRY_CODE, LIEN_FLAG FROM dbo.EMEA_INLAND_TREATY WHERE INLAND_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inlandRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandTreatyServiceRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland treaty screens so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaInlandTreatyByPeriod(ByVal deductibleAmount As Decimal) As List(Of EmeaInlandTreatyServiceRow)
            Dim result As New List(Of EmeaInlandTreatyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, INLAND_REF, STATUS_CODE, COUNTRY_CODE, LIEN_FLAG FROM dbo.EMEA_INLAND_TREATY WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandTreatyServiceRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland treaty loads before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaInlandTreatyByKey2(ByVal inlandRef As String) As List(Of EmeaInlandTreatyServiceRow)
            Dim result As New List(Of EmeaInlandTreatyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, INLAND_REF, STATUS_CODE, COUNTRY_CODE, LIEN_FLAG FROM dbo.EMEA_INLAND_TREATY WHERE INLAND_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inlandRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandTreatyServiceRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland treaty allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCancelledFlag3(ByVal rec As EmeaInlandTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland treaty reports on for sanction screening.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As EmeaInlandTreatyServiceRow) As List(Of String)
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
        ''' Emea inland treaty loads so finance can reconcile.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea inland treaty allocates once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaInlandTreatyByKey3(ByVal createdTs As DateTime) As List(Of EmeaInlandTreatyServiceRow)
            Dim result As New List(Of EmeaInlandTreatyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, INLAND_REF, STATUS_CODE, COUNTRY_CODE, LIEN_FLAG FROM dbo.EMEA_INLAND_TREATY WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandTreatyServiceRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland treaty extracts when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaInlandTreatyByStatus2(ByVal quantity As Integer) As List(Of EmeaInlandTreatyServiceRow)
            Dim result As New List(Of EmeaInlandTreatyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, INLAND_REF, STATUS_CODE, COUNTRY_CODE, LIEN_FLAG FROM dbo.EMEA_INLAND_TREATY WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandTreatyServiceRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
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
