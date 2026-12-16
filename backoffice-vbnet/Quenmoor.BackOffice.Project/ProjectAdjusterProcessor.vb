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

Namespace Quenmoor.BackOffice.Project

    ''' <summary>Project adjuster record as stored by the back office.</summary>
    Public Class ProjectAdjusterProcessorRow
        Public Property AdjusterNo As String
        Public Property ProjectRef As String
        Public Property PortOfLoading As String
        Public Property InsuredName As String
        Public Property LienFlag As Boolean
        Public Property ContactEmail As String
        Public Property Quantity As Integer
        Public Property SurveyorRef As String
        Public Property ContainerCount As Integer
        Public Property ReserveAmount As Decimal
        Public Property ExpiryDate As Date

    End Class

    ''' <summary>
    ''' Project adjuster enriches for the monthly bordereau.
    ''' </summary>
    Public Class ProjectAdjusterProcessor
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
        ''' Project adjuster re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateAdjusterNo(ByVal rec As ProjectAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AdjusterNo) Then
                problems.Add("Adjuster no is required")
            ElseIf rec.AdjusterNo.Length > 12 Then
                problems.Add("Adjuster no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 10 Then
                problems.Add("Project ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ProjectAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ProjectAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ProjectAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ProjectAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ProjectAdjusterProcessorRow) As List(Of String)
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
        ''' Project adjuster loads for sanction screening.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ProjectAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster validates for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ProjectAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ProjectAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ProjectAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1993, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster screens for the nightly close.
        ''' </summary>
        Public Function FindProjectAdjusterByPeriod(ByVal portOfLoading As String) As List(Of ProjectAdjusterProcessorRow)
            Dim result As New List(Of ProjectAdjusterProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, PROJECT_REF, PORT_OF_LOADING, INSURED_NAME, LIEN_FLAG FROM dbo.PROJECT_ADJUSTER WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectAdjusterProcessorRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project adjuster enriches once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectAdjusterByKey(ByVal containerCount As Integer) As List(Of ProjectAdjusterProcessorRow)
            Dim result As New List(Of ProjectAdjusterProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, PROJECT_REF, PORT_OF_LOADING, INSURED_NAME, LIEN_FLAG FROM dbo.PROJECT_ADJUSTER WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectAdjusterProcessorRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project adjuster enriches for the quarter-end accrual.
        ''' </summary>
        Public Function FindProjectAdjusterByStatus(ByVal adjusterNo As String) As List(Of ProjectAdjusterProcessorRow)
            Dim result As New List(Of ProjectAdjusterProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, PROJECT_REF, PORT_OF_LOADING, INSURED_NAME, LIEN_FLAG FROM dbo.PROJECT_ADJUSTER WHERE ADJUSTER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", adjusterNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectAdjusterProcessorRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project adjuster screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfLoading2(ByVal rec As ProjectAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As ProjectAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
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
