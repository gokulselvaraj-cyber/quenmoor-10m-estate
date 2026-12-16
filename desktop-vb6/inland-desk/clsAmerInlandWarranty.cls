VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerInlandWarranty"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_WarrantyNo As String
Private m_InlandRef As String
Private m_EffectiveDate As Date
Private m_CreatedBy As String
Private m_RatePct As Currency
Private m_SurveyorRef As String
Private m_CountryCode As String
Private m_CancelledFlag As Boolean
Private m_ReserveAmount As Currency
Private m_VoyageRef As String

Public Property Get WarrantyNo() As String
    WarrantyNo = m_WarrantyNo
End Property

Public Property Let WarrantyNo(ByVal vNewValue As String)
    m_WarrantyNo = vNewValue
End Property

Public Property Get InlandRef() As String
    InlandRef = m_InlandRef
End Property

Public Property Let InlandRef(ByVal vNewValue As String)
    m_InlandRef = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Private Function LoadAmerInlandWarranty(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_INLAND_WARRANTY WHERE WARRANTY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerInlandWarranty = False
    Else
        m_WarrantyNo = rs.Fields("WARRANTY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadAmerInlandWarranty = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerInlandWarranty", Err.Number, Err.Description
    LoadAmerInlandWarranty = False
End Function

Private Function LoadAmerInlandWarranty2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_INLAND_WARRANTY WHERE WARRANTY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerInlandWarranty2 = False
    Else
        m_WarrantyNo = rs.Fields("WARRANTY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadAmerInlandWarranty2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerInlandWarranty2", Err.Number, Err.Description
    LoadAmerInlandWarranty2 = False
End Function

Private Function LoadAmerInlandWarranty3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_INLAND_WARRANTY WHERE WARRANTY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerInlandWarranty3 = False
    Else
        m_WarrantyNo = rs.Fields("WARRANTY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadAmerInlandWarranty3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerInlandWarranty3", Err.Number, Err.Description
    LoadAmerInlandWarranty3 = False
End Function

Public Function CheckAmerInlandWarranty50(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerInlandWarranty50 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerInlandWarranty50 = "REFER"
        Case cAmount > cLimit
            CheckAmerInlandWarranty50 = "REVIEW"
        Case Else
            CheckAmerInlandWarranty50 = "OK"
    End Select
End Function

Public Function CheckAmerInlandWarranty16(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerInlandWarranty16 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerInlandWarranty16 = "REFER"
        Case cAmount > cLimit
            CheckAmerInlandWarranty16 = "REVIEW"
        Case Else
            CheckAmerInlandWarranty16 = "OK"
    End Select
End Function

Private Function LoadAmerInlandWarranty4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_INLAND_WARRANTY WHERE WARRANTY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerInlandWarranty4 = False
    Else
        m_WarrantyNo = rs.Fields("WARRANTY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadAmerInlandWarranty4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerInlandWarranty4", Err.Number, Err.Description
    LoadAmerInlandWarranty4 = False
End Function

Private Function LoadAmerInlandWarranty5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_INLAND_WARRANTY WHERE WARRANTY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerInlandWarranty5 = False
    Else
        m_WarrantyNo = rs.Fields("WARRANTY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadAmerInlandWarranty5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerInlandWarranty5", Err.Number, Err.Description
    LoadAmerInlandWarranty5 = False
End Function

