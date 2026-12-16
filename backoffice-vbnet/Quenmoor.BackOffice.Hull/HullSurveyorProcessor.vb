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

    ''' <summary>Hull surveyor record as stored by the back office.</summary>
    Public Class HullSurveyorProcessorRow
        Public Property SurveyorNo As String
        Public Property HullRef As String
        Public Property Remarks As String
        Public Property LienFlag As Boolean
        Public Property ContactEmail As String
        Public Property PortOfDischarge As String
        Public Property ExpiryDate As Date
        Public Property CreatedBy As String
        Public Property SumInsured As Decimal
        Public Property Quantity As Integer
        Public Property SettlementDate As Date
        Public Property CargoClass As String
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Hull surveyor allocates for sanction screening.
    ''' </summary>
    Public Class HullSurveyorProcessor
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
        ''' Hull surveyor recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorNo(ByVal rec As HullSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorNo) Then
                problems.Add("Surveyor no is required")
            ElseIf rec.SurveyorNo.Length > 12 Then
                problems.Add("Surveyor no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor posts for sanction screening.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As HullSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor validates for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As HullSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As HullSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor screens so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As HullSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As HullSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2010, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor reports on for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As HullSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As HullSurveyorProcessorRow) As List(Of String)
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
        ''' Hull surveyor recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As HullSurveyorProcessorRow) As List(Of String)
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
        ''' Hull surveyor reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As HullSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1992, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As HullSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As HullSurveyorProcessorRow) As List(Of String)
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
        ''' Hull surveyor enriches when the vessel changes flag.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull surveyor reverses so finance can reconcile.
        ''' </summary>
        Public Function FindHullSurveyorByStatus(ByVal expiryDate As Date) As List(Of HullSurveyorProcessorRow)
            Dim result As New List(Of HullSurveyorProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM dbo.HULL_SURVEYOR WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullSurveyorProcessorRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull surveyor allocates after the broker amends the slip.
        ''' </summary>
        Public Function FindHullSurveyorByStatus2(ByVal surveyorNo As String) As List(Of HullSurveyorProcessorRow)
            Dim result As New List(Of HullSurveyorProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM dbo.HULL_SURVEYOR WHERE SURVEYOR_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullSurveyorProcessorRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull surveyor recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function FindHullSurveyorOpen(ByVal remarks As String) As List(Of HullSurveyorProcessorRow)
            Dim result As New List(Of HullSurveyorProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM dbo.HULL_SURVEYOR WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullSurveyorProcessorRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull surveyor approves for sanction screening.
        ''' </summary>
        Public Function FindHullSurveyorByBroker(ByVal lienFlag As Boolean) As List(Of HullSurveyorProcessorRow)
            Dim result As New List(Of HullSurveyorProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM dbo.HULL_SURVEYOR WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullSurveyorProcessorRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull surveyor screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As HullSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor allocates before it reaches the ledger.
        ''' </summary>
        Public Function FindHullSurveyorByPeriod(ByVal settlementDate As Date) As List(Of HullSurveyorProcessorRow)
            Dim result As New List(Of HullSurveyorProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM dbo.HULL_SURVEYOR WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullSurveyorProcessorRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull surveyor posts for sanction screening.
        ''' </summary>
        Public Function FindHullSurveyorOpen2(ByVal sumInsured As Decimal) As List(Of HullSurveyorProcessorRow)
            Dim result As New List(Of HullSurveyorProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM dbo.HULL_SURVEYOR WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullSurveyorProcessorRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull surveyor enriches after the broker amends the slip.
        ''' </summary>
        Public Function FindHullSurveyorOpen3(ByVal quantity As Integer) As List(Of HullSurveyorProcessorRow)
            Dim result As New List(Of HullSurveyorProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM dbo.HULL_SURVEYOR WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullSurveyorProcessorRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull surveyor recalculates for sanction screening.
        ''' </summary>
        Public Function FindHullSurveyorByBroker2(ByVal lienFlag As Boolean) As List(Of HullSurveyorProcessorRow)
            Dim result As New List(Of HullSurveyorProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM dbo.HULL_SURVEYOR WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullSurveyorProcessorRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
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
