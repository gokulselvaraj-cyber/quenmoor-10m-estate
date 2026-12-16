VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerInlandPremium"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PremiumNo As String
Private m_InlandRef As String
Private m_StatusCode As String
Private m_CreatedBy As String
Private m_InsuredName As String
Private m_CountryCode As String
Private m_Priority As Long
Private m_SurveyorRef As String
Private m_LienFlag As Boolean

Public Property Get PremiumNo() As String
    PremiumNo = m_PremiumNo
End Property

Public Property Let PremiumNo(ByVal vNewValue As String)
    m_PremiumNo = vNewValue
End Property

Public Property Get InlandRef() As String
    InlandRef = m_InlandRef
End Property

Public Property Let InlandRef(ByVal vNewValue As String)
    m_InlandRef = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Private Function LoadAmerInlandPremium(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_INLAND_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerInlandPremium = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadAmerInlandPremium = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerInlandPremium", Err.Number, Err.Description
    LoadAmerInlandPremium = False
End Function

Public Function CheckAmerInlandPremium58(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerInlandPremium58 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerInlandPremium58 = "REFER"
        Case cAmount > cLimit
            CheckAmerInlandPremium58 = "REVIEW"
        Case Else
            CheckAmerInlandPremium58 = "OK"
    End Select
End Function

Private Function LoadAmerInlandPremium2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_INLAND_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerInlandPremium2 = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadAmerInlandPremium2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerInlandPremium2", Err.Number, Err.Description
    LoadAmerInlandPremium2 = False
End Function

Private Function LoadAmerInlandPremium3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_INLAND_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerInlandPremium3 = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadAmerInlandPremium3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerInlandPremium3", Err.Number, Err.Description
    LoadAmerInlandPremium3 = False
End Function

Private Function LoadAmerInlandPremium4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_INLAND_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerInlandPremium4 = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadAmerInlandPremium4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerInlandPremium4", Err.Number, Err.Description
    LoadAmerInlandPremium4 = False
End Function

Private Function LoadAmerInlandPremium5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_INLAND_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerInlandPremium5 = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadAmerInlandPremium5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerInlandPremium5", Err.Number, Err.Description
    LoadAmerInlandPremium5 = False
End Function

