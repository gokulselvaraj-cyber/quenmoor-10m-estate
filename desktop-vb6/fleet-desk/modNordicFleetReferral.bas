Attribute VB_Name = "modNordicFleetReferral"
Option Explicit

' Module modNordicFleetReferral - shared helpers for nordic fleet referral

Private Const MAX_NORDIC_FLEET_REFERRA As Long = 20000
Private m_ReferralNo As String
Private m_FleetRef As String
Private m_CreatedBy As String
Private m_BrokerRef As String
Private m_Remarks As String
Private m_SettlementDate As String
Private m_Quantity As String
Private m_Priority As String

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function FormatFleetRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatFleetRef = ""
        Exit Function
    End If
    FormatFleetRef = Trim$(CStr(v))
End Function

Public Function FormatPriority2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority2 = ""
        Exit Function
    End If
    FormatPriority2 = Trim$(CStr(v))
End Function

Public Function FormatReferralNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReferralNo = ""
        Exit Function
    End If
    FormatReferralNo = Trim$(CStr(v))
End Function

Public Function CheckNordicFleetReferral12(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicFleetReferral12 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicFleetReferral12 = "REFER"
        Case cAmount > cLimit
            CheckNordicFleetReferral12 = "REVIEW"
        Case Else
            CheckNordicFleetReferral12 = "OK"
    End Select
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Public Function CheckNordicFleetReferral86(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicFleetReferral86 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicFleetReferral86 = "REFER"
        Case cAmount > cLimit
            CheckNordicFleetReferral86 = "REVIEW"
        Case Else
            CheckNordicFleetReferral86 = "OK"
    End Select
End Function

Public Function FormatFleetRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatFleetRef2 = ""
        Exit Function
    End If
    FormatFleetRef2 = Trim$(CStr(v))
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadNordicFleetReferral(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_FLEET_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicFleetReferral = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadNordicFleetReferral = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicFleetReferral", Err.Number, Err.Description
    LoadNordicFleetReferral = False
End Function

Private Function LoadNordicFleetReferral2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_FLEET_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicFleetReferral2 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadNordicFleetReferral2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicFleetReferral2", Err.Number, Err.Description
    LoadNordicFleetReferral2 = False
End Function

