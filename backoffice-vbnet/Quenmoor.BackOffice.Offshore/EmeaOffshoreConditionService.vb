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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Emea offshore condition record as stored by the back office.</summary>
    Public Class EmeaOffshoreConditionServiceRow
        Public Property ConditionNo As String
        Public Property OffshoreRef As String
        Public Property CreatedTs As DateTime
        Public Property ContactEmail As String
        Public Property LienFlag As Boolean
        Public Property TaxAmount As Decimal
        Public Property TreatyRef As String
        Public Property VoyageRef As String
        Public Property GrossWeightKg As Decimal
        Public Property PerilCode As String

    End Class

    ''' <summary>
    ''' Emea offshore condition loads for the nightly close.
    ''' </summary>
    Public Class EmeaOffshoreConditionService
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
        ''' Emea offshore condition loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateConditionNo(ByVal rec As EmeaOffshoreConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ConditionNo) Then
                problems.Add("Condition no is required")
            ElseIf rec.ConditionNo.Length > 12 Then
                problems.Add("Condition no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore condition reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As EmeaOffshoreConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore condition recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaOffshoreConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore condition archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaOffshoreConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore condition archives for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaOffshoreConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore condition approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaOffshoreConditionServiceRow) As List(Of String)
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
        ''' Emea offshore condition extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaOffshoreConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore condition screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaOffshoreConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore condition extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaOffshoreConditionServiceRow) As List(Of String)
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
        ''' Emea offshore condition reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaOffshoreConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore condition flags for the nightly close.
        ''' </summary>
        Public Function FindEmeaOffshoreConditionByBroker(ByVal grossWeightKg As Decimal) As List(Of EmeaOffshoreConditionServiceRow)
            Dim result As New List(Of EmeaOffshoreConditionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, OFFSHORE_REF, CREATED_TS, CONTACT_EMAIL, LIEN_FLAG FROM dbo.EMEA_OFFSHORE_CONDITION WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreConditionServiceRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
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
        ''' Emea offshore condition reconciles for the monthly bordereau.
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
        ''' Emea offshore condition re-rates when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaOffshoreConditionByStatus(ByVal treatyRef As String) As List(Of EmeaOffshoreConditionServiceRow)
            Dim result As New List(Of EmeaOffshoreConditionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, OFFSHORE_REF, CREATED_TS, CONTACT_EMAIL, LIEN_FLAG FROM dbo.EMEA_OFFSHORE_CONDITION WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreConditionServiceRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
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
