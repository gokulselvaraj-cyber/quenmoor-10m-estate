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

    ''' <summary>Emea fleet deductible record as stored by the back office.</summary>
    Public Class EmeaFleetDeductibleServiceRow
        Public Property DeductibleNo As String
        Public Property FleetRef As String
        Public Property StatusCode As String
        Public Property DeductibleAmount As Decimal
        Public Property SettlementDate As Date
        Public Property CountryCode As String
        Public Property ReserveAmount As Decimal
        Public Property CreatedTs As DateTime
        Public Property ContainerCount As Integer
        Public Property PortOfLoading As String
        Public Property CancelledFlag As Boolean
        Public Property CreatedBy As String
        Public Property SumInsured As Decimal
        Public Property SurveyorRef As String

    End Class

    ''' <summary>
    ''' Emea fleet deductible archives for sanction screening.
    ''' </summary>
    Public Class EmeaFleetDeductibleService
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
        ''' Emea fleet deductible validates for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleNo(ByVal rec As EmeaFleetDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DeductibleNo) Then
                problems.Add("Deductible no is required")
            ElseIf rec.DeductibleNo.Length > 12 Then
                problems.Add("Deductible no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet deductible enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As EmeaFleetDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet deductible reverses for the nightly close.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaFleetDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet deductible recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaFleetDeductibleServiceRow) As List(Of String)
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
        ''' Emea fleet deductible posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaFleetDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2009, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet deductible posts for sanction screening.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaFleetDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet deductible allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaFleetDeductibleServiceRow) As List(Of String)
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
        ''' Emea fleet deductible allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaFleetDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2004, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet deductible enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaFleetDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet deductible reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaFleetDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet deductible validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaFleetDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet deductible recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaFleetDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet deductible reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaFleetDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet deductible reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaFleetDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet deductible extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As EmeaFleetDeductibleServiceRow) As List(Of String)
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
        ''' Emea fleet deductible reports on so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaFleetDeductibleByStatus(ByVal deductibleNo As String) As List(Of EmeaFleetDeductibleServiceRow)
            Dim result As New List(Of EmeaFleetDeductibleServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, FLEET_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE FROM dbo.EMEA_FLEET_DEDUCTIBLE WHERE DEDUCTIBLE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetDeductibleServiceRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet deductible extracts before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
