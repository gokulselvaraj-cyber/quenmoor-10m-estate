Attribute VB_Name = "modApacReinsuranceRetrocession"
Option Explicit

' Module modApacReinsuranceRetrocession - shared helpers for apac reinsurance retrocession

Private Const MAX_APAC_REINSURANCE_RET As Long = 20000
Private m_RetrocessionNo As String
Private m_ReinsuranceRef As String
Private m_PerilCode As String
Private m_LineCount As String
Private m_PortOfLoading As String
Private m_ExpiryDate As String
Private m_PortOfDischarge As String
Private m_ContainerCount As String

Private Function LoadApacReinsuranceRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_REINSURANCE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacReinsuranceRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        LoadApacReinsuranceRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacReinsuranceRetrocession", Err.Number, Err.Description
    LoadApacReinsuranceRetrocession = False
End Function

Private Function LoadApacReinsuranceRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_REINSURANCE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacReinsuranceRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        LoadApacReinsuranceRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacReinsuranceRetrocession2", Err.Number, Err.Description
    LoadApacReinsuranceRetrocession2 = False
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

Public Function CheckApacReinsuranceRetrocession15(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacReinsuranceRetrocession15 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacReinsuranceRetrocession15 = "REFER"
        Case cAmount > cLimit
            CheckApacReinsuranceRetrocession15 = "REVIEW"
        Case Else
            CheckApacReinsuranceRetrocession15 = "OK"
    End Select
End Function

