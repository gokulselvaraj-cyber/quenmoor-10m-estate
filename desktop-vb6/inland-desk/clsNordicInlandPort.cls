VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicInlandPort"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PortNo As String
Private m_InlandRef As String
Private m_VoyageRef As String
Private m_TaxAmount As Currency
Private m_ContainerCount As Long
Private m_InsuredName As String
Private m_SumInsured As Currency
Private m_VesselName As String
Private m_SurveyorRef As String
Private m_TreatyRef As String

Public Property Get PortNo() As String
    PortNo = m_PortNo
End Property

Public Property Let PortNo(ByVal vNewValue As String)
    m_PortNo = vNewValue
End Property

Public Property Get InlandRef() As String
    InlandRef = m_InlandRef
End Property

Public Property Let InlandRef(ByVal vNewValue As String)
    m_InlandRef = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Private Function LoadNordicInlandPort(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_PORT WHERE PORT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandPort = False
    Else
        m_PortNo = rs.Fields("PORT_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadNordicInlandPort = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandPort", Err.Number, Err.Description
    LoadNordicInlandPort = False
End Function

Public Function CheckNordicInlandPort35(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandPort35 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicInlandPort35 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandPort35 = "REVIEW"
        Case Else
            CheckNordicInlandPort35 = "OK"
    End Select
End Function

Private Function LoadNordicInlandPort2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_PORT WHERE PORT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandPort2 = False
    Else
        m_PortNo = rs.Fields("PORT_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadNordicInlandPort2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandPort2", Err.Number, Err.Description
    LoadNordicInlandPort2 = False
End Function

Public Function CheckNordicInlandPort97(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandPort97 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicInlandPort97 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandPort97 = "REVIEW"
        Case Else
            CheckNordicInlandPort97 = "OK"
    End Select
End Function

Private Function LoadNordicInlandPort3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_PORT WHERE PORT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandPort3 = False
    Else
        m_PortNo = rs.Fields("PORT_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadNordicInlandPort3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandPort3", Err.Number, Err.Description
    LoadNordicInlandPort3 = False
End Function

Public Function CheckNordicInlandPort18(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandPort18 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicInlandPort18 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandPort18 = "REVIEW"
        Case Else
            CheckNordicInlandPort18 = "OK"
    End Select
End Function

Public Function CheckNordicInlandPort82(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandPort82 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicInlandPort82 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandPort82 = "REVIEW"
        Case Else
            CheckNordicInlandPort82 = "OK"
    End Select
End Function

Private Function LoadNordicInlandPort4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_PORT WHERE PORT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandPort4 = False
    Else
        m_PortNo = rs.Fields("PORT_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadNordicInlandPort4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandPort4", Err.Number, Err.Description
    LoadNordicInlandPort4 = False
End Function

