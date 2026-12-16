Attribute VB_Name = "modEmeaStorageRetrocession"
Option Explicit

' Module modEmeaStorageRetrocession - shared helpers for emea storage retrocession

Private Const MAX_EMEA_STORAGE_RETROCE As Long = 500
Private m_RetrocessionNo As String
Private m_StorageRef As String
Private m_StatusCode As String
Private m_SettlementDate As String
Private m_Remarks As String
Private m_SurveyorRef As String
Private m_ApprovedFlag As String
Private m_ContactEmail As String

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatStorageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef = ""
        Exit Function
    End If
    FormatStorageRef = Trim$(CStr(v))
End Function

Private Function LoadEmeaStorageRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadEmeaStorageRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageRetrocession", Err.Number, Err.Description
    LoadEmeaStorageRetrocession = False
End Function

Public Function FormatContactEmail2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail2 = ""
        Exit Function
    End If
    FormatContactEmail2 = Trim$(CStr(v))
End Function

Public Function FormatStorageRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef2 = ""
        Exit Function
    End If
    FormatStorageRef2 = Trim$(CStr(v))
End Function

Public Function FormatStorageRef3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef3 = ""
        Exit Function
    End If
    FormatStorageRef3 = Trim$(CStr(v))
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Private Function LoadEmeaStorageRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadEmeaStorageRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageRetrocession2", Err.Number, Err.Description
    LoadEmeaStorageRetrocession2 = False
End Function

Private Function LoadEmeaStorageRetrocession3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageRetrocession3 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadEmeaStorageRetrocession3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageRetrocession3", Err.Number, Err.Description
    LoadEmeaStorageRetrocession3 = False
End Function

Public Function FormatStorageRef4(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef4 = ""
        Exit Function
    End If
    FormatStorageRef4 = Trim$(CStr(v))
End Function

Private Function LoadEmeaStorageRetrocession4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageRetrocession4 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadEmeaStorageRetrocession4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageRetrocession4", Err.Number, Err.Description
    LoadEmeaStorageRetrocession4 = False
End Function

Private Function LoadEmeaStorageRetrocession5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageRetrocession5 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadEmeaStorageRetrocession5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageRetrocession5", Err.Number, Err.Description
    LoadEmeaStorageRetrocession5 = False
End Function

Private Function LoadEmeaStorageRetrocession6(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageRetrocession6 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadEmeaStorageRetrocession6 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageRetrocession6", Err.Number, Err.Description
    LoadEmeaStorageRetrocession6 = False
End Function

