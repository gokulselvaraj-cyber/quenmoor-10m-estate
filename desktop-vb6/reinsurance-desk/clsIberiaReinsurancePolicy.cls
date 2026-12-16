VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsIberiaReinsurancePolicy"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PolicyNo As String
Private m_ReinsuranceRef As String
Private m_LienFlag As Boolean
Private m_Remarks As String
Private m_CargoClass As String
Private m_StatusCode As String
Private m_ContainerCount As Long
Private m_ExpiryDate As Date
Private m_VoyageRef As String

Public Property Get PolicyNo() As String
    PolicyNo = m_PolicyNo
End Property

Public Property Let PolicyNo(ByVal vNewValue As String)
    m_PolicyNo = vNewValue
End Property

Public Property Get ReinsuranceRef() As String
    ReinsuranceRef = m_ReinsuranceRef
End Property

Public Property Let ReinsuranceRef(ByVal vNewValue As String)
    m_ReinsuranceRef = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Function CheckIberiaReinsurancePolicy32(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaReinsurancePolicy32 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaReinsurancePolicy32 = "REFER"
        Case cAmount > cLimit
            CheckIberiaReinsurancePolicy32 = "REVIEW"
        Case Else
            CheckIberiaReinsurancePolicy32 = "OK"
    End Select
End Function

Public Function CheckIberiaReinsurancePolicy85(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaReinsurancePolicy85 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaReinsurancePolicy85 = "REFER"
        Case cAmount > cLimit
            CheckIberiaReinsurancePolicy85 = "REVIEW"
        Case Else
            CheckIberiaReinsurancePolicy85 = "OK"
    End Select
End Function

Public Function CheckIberiaReinsurancePolicy49(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaReinsurancePolicy49 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaReinsurancePolicy49 = "REFER"
        Case cAmount > cLimit
            CheckIberiaReinsurancePolicy49 = "REVIEW"
        Case Else
            CheckIberiaReinsurancePolicy49 = "OK"
    End Select
End Function

Public Function CheckIberiaReinsurancePolicy37(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaReinsurancePolicy37 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaReinsurancePolicy37 = "REFER"
        Case cAmount > cLimit
            CheckIberiaReinsurancePolicy37 = "REVIEW"
        Case Else
            CheckIberiaReinsurancePolicy37 = "OK"
    End Select
End Function

Public Function CheckIberiaReinsurancePolicy94(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaReinsurancePolicy94 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaReinsurancePolicy94 = "REFER"
        Case cAmount > cLimit
            CheckIberiaReinsurancePolicy94 = "REVIEW"
        Case Else
            CheckIberiaReinsurancePolicy94 = "OK"
    End Select
End Function

Private Function LoadIberiaReinsurancePolicy(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_REINSURANCE_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaReinsurancePolicy = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadIberiaReinsurancePolicy = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaReinsurancePolicy", Err.Number, Err.Description
    LoadIberiaReinsurancePolicy = False
End Function

Private Function LoadIberiaReinsurancePolicy2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_REINSURANCE_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaReinsurancePolicy2 = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadIberiaReinsurancePolicy2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaReinsurancePolicy2", Err.Number, Err.Description
    LoadIberiaReinsurancePolicy2 = False
End Function

Public Function CheckIberiaReinsurancePolicy88(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaReinsurancePolicy88 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaReinsurancePolicy88 = "REFER"
        Case cAmount > cLimit
            CheckIberiaReinsurancePolicy88 = "REVIEW"
        Case Else
            CheckIberiaReinsurancePolicy88 = "OK"
    End Select
End Function

