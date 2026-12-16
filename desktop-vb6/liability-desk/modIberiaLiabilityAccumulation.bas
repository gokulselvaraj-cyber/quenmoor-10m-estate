Attribute VB_Name = "modIberiaLiabilityAccumulation"
Option Explicit

' Module modIberiaLiabilityAccumulation - shared helpers for iberia liability accumulation

Private Const MAX_IBERIA_LIABILITY_ACC As Long = 20000
Private m_AccumulationNo As String
Private m_LiabilityRef As String
Private m_ContainerCount As String
Private m_TreatyRef As String
Private m_PerilCode As String
Private m_ApprovedFlag As String
Private m_SurveyorRef As String
Private m_LienFlag As String

Public Function CheckIberiaLiabilityAccumulation2(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilityAccumulation2 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaLiabilityAccumulation2 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilityAccumulation2 = "REVIEW"
        Case Else
            CheckIberiaLiabilityAccumulation2 = "OK"
    End Select
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function FormatLiabilityRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLiabilityRef = ""
        Exit Function
    End If
    FormatLiabilityRef = Trim$(CStr(v))
End Function

Public Function CheckIberiaLiabilityAccumulation71(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilityAccumulation71 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaLiabilityAccumulation71 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilityAccumulation71 = "REVIEW"
        Case Else
            CheckIberiaLiabilityAccumulation71 = "OK"
    End Select
End Function

Private Function LoadIberiaLiabilityAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_LIABILITY_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaLiabilityAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadIberiaLiabilityAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaLiabilityAccumulation", Err.Number, Err.Description
    LoadIberiaLiabilityAccumulation = False
End Function

Private Function LoadIberiaLiabilityAccumulation2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_LIABILITY_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaLiabilityAccumulation2 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadIberiaLiabilityAccumulation2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaLiabilityAccumulation2", Err.Number, Err.Description
    LoadIberiaLiabilityAccumulation2 = False
End Function

Public Function FormatAccumulationNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatAccumulationNo = ""
        Exit Function
    End If
    FormatAccumulationNo = Trim$(CStr(v))
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Private Function LoadIberiaLiabilityAccumulation3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_LIABILITY_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaLiabilityAccumulation3 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadIberiaLiabilityAccumulation3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaLiabilityAccumulation3", Err.Number, Err.Description
    LoadIberiaLiabilityAccumulation3 = False
End Function

Private Function LoadIberiaLiabilityAccumulation4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_LIABILITY_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaLiabilityAccumulation4 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadIberiaLiabilityAccumulation4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaLiabilityAccumulation4", Err.Number, Err.Description
    LoadIberiaLiabilityAccumulation4 = False
End Function

Public Function CheckIberiaLiabilityAccumulation58(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilityAccumulation58 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaLiabilityAccumulation58 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilityAccumulation58 = "REVIEW"
        Case Else
            CheckIberiaLiabilityAccumulation58 = "OK"
    End Select
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Private Function LoadIberiaLiabilityAccumulation5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_LIABILITY_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaLiabilityAccumulation5 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadIberiaLiabilityAccumulation5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaLiabilityAccumulation5", Err.Number, Err.Description
    LoadIberiaLiabilityAccumulation5 = False
End Function

Public Function FormatLiabilityRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLiabilityRef2 = ""
        Exit Function
    End If
    FormatLiabilityRef2 = Trim$(CStr(v))
End Function

