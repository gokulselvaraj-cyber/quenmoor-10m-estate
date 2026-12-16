Attribute VB_Name = "modGulfReinsuranceRetrocession"
Option Explicit

' Module modGulfReinsuranceRetrocession - shared helpers for gulf reinsurance retrocession

Private Const MAX_GULF_REINSURANCE_RET As Long = 20000
Private m_RetrocessionNo As String
Private m_ReinsuranceRef As String
Private m_BrokerRef As String
Private m_TreatyRef As String
Private m_StatusCode As String
Private m_Quantity As String
Private m_ApprovedFlag As String
Private m_CreatedTs As String

Public Function CheckGulfReinsuranceRetrocession30(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckGulfReinsuranceRetrocession30 = "INVALID"
        Case cAmount > cLimit * 3
            CheckGulfReinsuranceRetrocession30 = "REFER"
        Case cAmount > cLimit
            CheckGulfReinsuranceRetrocession30 = "REVIEW"
        Case Else
            CheckGulfReinsuranceRetrocession30 = "OK"
    End Select
End Function

Public Function CheckGulfReinsuranceRetrocession33(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckGulfReinsuranceRetrocession33 = "INVALID"
        Case cAmount > cLimit * 2
            CheckGulfReinsuranceRetrocession33 = "REFER"
        Case cAmount > cLimit
            CheckGulfReinsuranceRetrocession33 = "REVIEW"
        Case Else
            CheckGulfReinsuranceRetrocession33 = "OK"
    End Select
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function CheckGulfReinsuranceRetrocession86(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckGulfReinsuranceRetrocession86 = "INVALID"
        Case cAmount > cLimit * 3
            CheckGulfReinsuranceRetrocession86 = "REFER"
        Case cAmount > cLimit
            CheckGulfReinsuranceRetrocession86 = "REVIEW"
        Case Else
            CheckGulfReinsuranceRetrocession86 = "OK"
    End Select
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Public Function FormatReinsuranceRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReinsuranceRef = ""
        Exit Function
    End If
    FormatReinsuranceRef = Trim$(CStr(v))
End Function

Public Function FormatCancelledFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag = ""
        Exit Function
    End If
    FormatCancelledFlag = Trim$(CStr(v))
End Function

Private Function LoadGulfReinsuranceRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_REINSURANCE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfReinsuranceRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadGulfReinsuranceRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfReinsuranceRetrocession", Err.Number, Err.Description
    LoadGulfReinsuranceRetrocession = False
End Function

Public Function CheckGulfReinsuranceRetrocession40(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckGulfReinsuranceRetrocession40 = "INVALID"
        Case cAmount > cLimit * 3
            CheckGulfReinsuranceRetrocession40 = "REFER"
        Case cAmount > cLimit
            CheckGulfReinsuranceRetrocession40 = "REVIEW"
        Case Else
            CheckGulfReinsuranceRetrocession40 = "OK"
    End Select
End Function

