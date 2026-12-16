Attribute VB_Name = "modIberiaFleetReferral"
Option Explicit

' Module modIberiaFleetReferral - shared helpers for iberia fleet referral

Private Const MAX_IBERIA_FLEET_REFERRA As Long = 5000
Private m_ReferralNo As String
Private m_FleetRef As String
Private m_UpdatedTs As String
Private m_LienFlag As String
Private m_GrossAmount As String
Private m_StatusCode As String
Private m_CreatedTs As String
Private m_ReserveAmount As String

Private Function LoadIberiaFleetReferral(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_FLEET_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaFleetReferral = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadIberiaFleetReferral = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaFleetReferral", Err.Number, Err.Description
    LoadIberiaFleetReferral = False
End Function

Public Function CheckIberiaFleetReferral10(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaFleetReferral10 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaFleetReferral10 = "REFER"
        Case cAmount > cLimit
            CheckIberiaFleetReferral10 = "REVIEW"
        Case Else
            CheckIberiaFleetReferral10 = "OK"
    End Select
End Function

Public Function CheckIberiaFleetReferral9(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaFleetReferral9 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaFleetReferral9 = "REFER"
        Case cAmount > cLimit
            CheckIberiaFleetReferral9 = "REVIEW"
        Case Else
            CheckIberiaFleetReferral9 = "OK"
    End Select
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckIberiaFleetReferral48(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaFleetReferral48 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaFleetReferral48 = "REFER"
        Case cAmount > cLimit
            CheckIberiaFleetReferral48 = "REVIEW"
        Case Else
            CheckIberiaFleetReferral48 = "OK"
    End Select
End Function

