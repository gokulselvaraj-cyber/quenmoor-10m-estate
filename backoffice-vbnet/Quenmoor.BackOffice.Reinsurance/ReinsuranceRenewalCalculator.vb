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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance renewal record as stored by the back office.</summary>
    Public Class ReinsuranceRenewalCalculatorRow
        Public Property RenewalNo As String
        Public Property ReinsuranceRef As String
        Public Property ContainerCount As Integer
        Public Property ExpiryDate As Date
        Public Property ApprovedFlag As Boolean
        Public Property VoyageRef As String
        Public Property EffectiveDate As Date
        Public Property CurrencyCode As String
        Public Property VesselName As String
        Public Property LienFlag As Boolean
        Public Property BrokerRef As String

    End Class

    ''' <summary>
    ''' Reinsurance renewal re-rates for the quarter-end accrual.
    ''' </summary>
    Public Class ReinsuranceRenewalCalculator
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
        ''' Reinsurance renewal flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRenewalNo(ByVal rec As ReinsuranceRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RenewalNo) Then
                problems.Add("Renewal no is required")
            ElseIf rec.RenewalNo.Length > 12 Then
                problems.Add("Renewal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance renewal flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 10 Then
                problems.Add("Reinsurance ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance renewal screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ReinsuranceRenewalCalculatorRow) As List(Of String)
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
        ''' Reinsurance renewal recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ReinsuranceRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2001, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance renewal reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ReinsuranceRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance renewal reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ReinsuranceRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance renewal validates for the nightly close.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ReinsuranceRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2001, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance renewal archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ReinsuranceRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance renewal validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ReinsuranceRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance renewal validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ReinsuranceRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance renewal reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ReinsuranceRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance renewal loads when the vessel changes flag.
        ''' </summary>
        Public Function FindReinsuranceRenewalByBroker(ByVal containerCount As Integer) As List(Of ReinsuranceRenewalCalculatorRow)
            Dim result As New List(Of ReinsuranceRenewalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, REINSURANCE_REF, CONTAINER_COUNT, EXPIRY_DATE, APPROVED_FLAG FROM dbo.REINSURANCE_RENEWAL WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceRenewalCalculatorRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance renewal archives for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance renewal allocates so finance can reconcile.
        ''' </summary>
        Public Function FindReinsuranceRenewalByKey(ByVal containerCount As Integer) As List(Of ReinsuranceRenewalCalculatorRow)
            Dim result As New List(Of ReinsuranceRenewalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, REINSURANCE_REF, CONTAINER_COUNT, EXPIRY_DATE, APPROVED_FLAG FROM dbo.REINSURANCE_RENEWAL WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceRenewalCalculatorRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance renewal re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateReinsuranceRef2(ByVal rec As ReinsuranceRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 10 Then
                problems.Add("Reinsurance ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance renewal flags for the nightly close.
        ''' </summary>
        Public Function FindReinsuranceRenewalByBroker2(ByVal lienFlag As Boolean) As List(Of ReinsuranceRenewalCalculatorRow)
            Dim result As New List(Of ReinsuranceRenewalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, REINSURANCE_REF, CONTAINER_COUNT, EXPIRY_DATE, APPROVED_FLAG FROM dbo.REINSURANCE_RENEWAL WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceRenewalCalculatorRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance renewal reverses for the nightly close.
        ''' </summary>
        Public Function FindReinsuranceRenewalByBroker3(ByVal vesselName As String) As List(Of ReinsuranceRenewalCalculatorRow)
            Dim result As New List(Of ReinsuranceRenewalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, REINSURANCE_REF, CONTAINER_COUNT, EXPIRY_DATE, APPROVED_FLAG FROM dbo.REINSURANCE_RENEWAL WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceRenewalCalculatorRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance renewal allocates for sanction screening.
        ''' </summary>
        Public Function FindReinsuranceRenewalOpen(ByVal voyageRef As String) As List(Of ReinsuranceRenewalCalculatorRow)
            Dim result As New List(Of ReinsuranceRenewalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, REINSURANCE_REF, CONTAINER_COUNT, EXPIRY_DATE, APPROVED_FLAG FROM dbo.REINSURANCE_RENEWAL WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceRenewalCalculatorRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance renewal extracts when the surveyor report arrives.
        ''' </summary>
        Public Function FindReinsuranceRenewalByStatus(ByVal containerCount As Integer) As List(Of ReinsuranceRenewalCalculatorRow)
            Dim result As New List(Of ReinsuranceRenewalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, REINSURANCE_REF, CONTAINER_COUNT, EXPIRY_DATE, APPROVED_FLAG FROM dbo.REINSURANCE_RENEWAL WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceRenewalCalculatorRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance renewal recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReinsuranceRef3(ByVal rec As ReinsuranceRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 10 Then
                problems.Add("Reinsurance ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance renewal archives ahead of the audit cut-off.
        ''' </summary>
        Public Function FindReinsuranceRenewalByKey2(ByVal effectiveDate As Date) As List(Of ReinsuranceRenewalCalculatorRow)
            Dim result As New List(Of ReinsuranceRenewalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, REINSURANCE_REF, CONTAINER_COUNT, EXPIRY_DATE, APPROVED_FLAG FROM dbo.REINSURANCE_RENEWAL WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceRenewalCalculatorRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance renewal validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As ReinsuranceRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance renewal reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRenewalNo2(ByVal rec As ReinsuranceRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RenewalNo) Then
                problems.Add("Renewal no is required")
            ElseIf rec.RenewalNo.Length > 12 Then
                problems.Add("Renewal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance renewal archives when the vessel changes flag.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
