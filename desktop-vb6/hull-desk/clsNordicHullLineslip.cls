VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicHullLineslip"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_LineslipNo As String
Private m_HullRef As String
Private m_TreatyRef As String
Private m_CancelledFlag As Boolean
Private m_EffectiveDate As Date
Private m_GrossAmount As Currency
Private m_SumInsured As Currency
Private m_ContainerCount As Long
Private m_Remarks As String

Public Property Get LineslipNo() As String
    LineslipNo = m_LineslipNo
End Property

Public Property Let LineslipNo(ByVal vNewValue As String)
    m_LineslipNo = vNewValue
End Property

Public Property Get HullRef() As String
    HullRef = m_HullRef
End Property

Public Property Let HullRef(ByVal vNewValue As String)
    m_HullRef = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Private Function LoadNordicHullLineslip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_HULL_LINESLIP WHERE LINESLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicHullLineslip = False
    Else
        m_LineslipNo = rs.Fields("LINESLIP_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        LoadNordicHullLineslip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicHullLineslip", Err.Number, Err.Description
    LoadNordicHullLineslip = False
End Function

Public Function CheckNordicHullLineslip74(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullLineslip74 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicHullLineslip74 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullLineslip74 = "REVIEW"
        Case Else
            CheckNordicHullLineslip74 = "OK"
    End Select
End Function

Public Function CheckNordicHullLineslip42(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullLineslip42 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicHullLineslip42 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullLineslip42 = "REVIEW"
        Case Else
            CheckNordicHullLineslip42 = "OK"
    End Select
End Function

Private Function LoadNordicHullLineslip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_HULL_LINESLIP WHERE LINESLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicHullLineslip2 = False
    Else
        m_LineslipNo = rs.Fields("LINESLIP_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        LoadNordicHullLineslip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicHullLineslip2", Err.Number, Err.Description
    LoadNordicHullLineslip2 = False
End Function

Private Function LoadNordicHullLineslip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_HULL_LINESLIP WHERE LINESLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicHullLineslip3 = False
    Else
        m_LineslipNo = rs.Fields("LINESLIP_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        LoadNordicHullLineslip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicHullLineslip3", Err.Number, Err.Description
    LoadNordicHullLineslip3 = False
End Function

