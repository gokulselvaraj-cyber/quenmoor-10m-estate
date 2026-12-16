VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsInlandPolicy"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PolicyNo As String
Private m_InlandRef As String
Private m_PerilCode As String
Private m_TreatyRef As String
Private m_CreatedBy As String
Private m_SurveyorRef As String
Private m_Quantity As Long
Private m_DeductibleAmount As Currency
Private m_CargoClass As String

Public Property Get PolicyNo() As String
    PolicyNo = m_PolicyNo
End Property

Public Property Let PolicyNo(ByVal vNewValue As String)
    m_PolicyNo = vNewValue
End Property

Public Property Get InlandRef() As String
    InlandRef = m_InlandRef
End Property

Public Property Let InlandRef(ByVal vNewValue As String)
    m_InlandRef = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
End Property

Private Function LoadInlandPolicy(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM INLAND_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadInlandPolicy = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadInlandPolicy = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadInlandPolicy", Err.Number, Err.Description
    LoadInlandPolicy = False
End Function

Public Function CheckInlandPolicy90(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckInlandPolicy90 = "INVALID"
        Case cAmount > cLimit * 5
            CheckInlandPolicy90 = "REFER"
        Case cAmount > cLimit
            CheckInlandPolicy90 = "REVIEW"
        Case Else
            CheckInlandPolicy90 = "OK"
    End Select
End Function

Private Function LoadInlandPolicy2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM INLAND_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadInlandPolicy2 = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadInlandPolicy2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadInlandPolicy2", Err.Number, Err.Description
    LoadInlandPolicy2 = False
End Function

Private Function LoadInlandPolicy3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM INLAND_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadInlandPolicy3 = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadInlandPolicy3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadInlandPolicy3", Err.Number, Err.Description
    LoadInlandPolicy3 = False
End Function

Public Function CheckInlandPolicy41(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckInlandPolicy41 = "INVALID"
        Case cAmount > cLimit * 3
            CheckInlandPolicy41 = "REFER"
        Case cAmount > cLimit
            CheckInlandPolicy41 = "REVIEW"
        Case Else
            CheckInlandPolicy41 = "OK"
    End Select
End Function

Private Function LoadInlandPolicy4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM INLAND_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadInlandPolicy4 = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadInlandPolicy4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadInlandPolicy4", Err.Number, Err.Description
    LoadInlandPolicy4 = False
End Function

