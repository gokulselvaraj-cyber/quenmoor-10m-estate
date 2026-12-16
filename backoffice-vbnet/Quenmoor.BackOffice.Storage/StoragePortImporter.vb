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

Namespace Quenmoor.BackOffice.Storage

    ''' <summary>Storage port record as stored by the back office.</summary>
    Public Class StoragePortImporterRow
        Public Property PortNo As String
        Public Property StorageRef As String
        Public Property CountryCode As String
        Public Property UpdatedTs As DateTime
        Public Property CreatedBy As String
        Public Property CargoClass As String
        Public Property Quantity As Integer
        Public Property ContactEmail As String
        Public Property SurveyorRef As String
        Public Property TreatyRef As String
        Public Property InsuredName As String
        Public Property VoyageRef As String

    End Class

    ''' <summary>
    ''' Storage port enriches for the nightly close.
    ''' </summary>
    Public Class StoragePortImporter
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
        ''' Storage port reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortNo(ByVal rec As StoragePortImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortNo) Then
                problems.Add("Port no is required")
            ElseIf rec.PortNo.Length > 12 Then
                problems.Add("Port no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage port re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StoragePortImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage port re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As StoragePortImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage port approves for sanction screening.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As StoragePortImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage port archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As StoragePortImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage port archives for sanction screening.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As StoragePortImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage port allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As StoragePortImporterRow) As List(Of String)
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
        ''' Storage port reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As StoragePortImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage port approves for sanction screening.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As StoragePortImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage port archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As StoragePortImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage port posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As StoragePortImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage port validates for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As StoragePortImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage port recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As StoragePortImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage port loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As StoragePortImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage port extracts for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As StoragePortImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage port flags when the surveyor report arrives.
        ''' </summary>
        Public Function FindStoragePortByKey(ByVal createdBy As String) As List(Of StoragePortImporterRow)
            Dim result As New List(Of StoragePortImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM dbo.STORAGE_PORT WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StoragePortImporterRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage port reports on so finance can reconcile.
        ''' </summary>
        Public Function FindStoragePortByKey2(ByVal surveyorRef As String) As List(Of StoragePortImporterRow)
            Dim result As New List(Of StoragePortImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM dbo.STORAGE_PORT WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StoragePortImporterRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage port re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortNo2(ByVal rec As StoragePortImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortNo) Then
                problems.Add("Port no is required")
            ElseIf rec.PortNo.Length > 12 Then
                problems.Add("Port no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage port posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As StoragePortImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage port validates before it reaches the ledger.
        ''' </summary>
        Public Function FindStoragePortByBroker(ByVal updatedTs As DateTime) As List(Of StoragePortImporterRow)
            Dim result As New List(Of StoragePortImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM dbo.STORAGE_PORT WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StoragePortImporterRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage port loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStorageRef2(ByVal rec As StoragePortImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
