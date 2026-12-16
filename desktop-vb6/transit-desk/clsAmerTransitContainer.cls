VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerTransitContainer"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_ContainerNo As String
Private m_TransitRef As String
Private m_LienFlag As Boolean
Private m_GrossAmount As Currency
Private m_Quantity As Long
Private m_Priority As Long
Private m_LineCount As Long
Private m_ContactEmail As String
Private m_GrossWeightKg As Currency
Private m_ContainerCount As Long
Private m_EffectiveDate As Date
Private m_ApprovedFlag As Boolean

Public Property Get ContainerNo() As String
    ContainerNo = m_ContainerNo
End Property

Public Property Let ContainerNo(ByVal vNewValue As String)
    m_ContainerNo = vNewValue
End Property

Public Property Get TransitRef() As String
    TransitRef = m_TransitRef
End Property

Public Property Let TransitRef(ByVal vNewValue As String)
    m_TransitRef = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Private Function LoadAmerTransitContainer(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_TRANSIT_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerTransitContainer = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadAmerTransitContainer = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerTransitContainer", Err.Number, Err.Description
    LoadAmerTransitContainer = False
End Function

Private Function LoadAmerTransitContainer2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_TRANSIT_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerTransitContainer2 = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadAmerTransitContainer2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerTransitContainer2", Err.Number, Err.Description
    LoadAmerTransitContainer2 = False
End Function

Private Function LoadAmerTransitContainer3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_TRANSIT_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerTransitContainer3 = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadAmerTransitContainer3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerTransitContainer3", Err.Number, Err.Description
    LoadAmerTransitContainer3 = False
End Function

Private Function LoadAmerTransitContainer4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_TRANSIT_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerTransitContainer4 = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadAmerTransitContainer4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerTransitContainer4", Err.Number, Err.Description
    LoadAmerTransitContainer4 = False
End Function

Private Function LoadAmerTransitContainer5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_TRANSIT_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerTransitContainer5 = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadAmerTransitContainer5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerTransitContainer5", Err.Number, Err.Description
    LoadAmerTransitContainer5 = False
End Function

