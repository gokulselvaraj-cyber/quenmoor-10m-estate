VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicFleetWarranty"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_WarrantyNo As String
Private m_FleetRef As String
Private m_Quantity As Long
Private m_TreatyRef As String
Private m_LienFlag As Boolean
Private m_VoyageRef As String
Private m_ExpiryDate As Date
Private m_Remarks As String
Private m_BrokerRef As String

Public Property Get WarrantyNo() As String
    WarrantyNo = m_WarrantyNo
End Property

Public Property Let WarrantyNo(ByVal vNewValue As String)
    m_WarrantyNo = vNewValue
End Property

Public Property Get FleetRef() As String
    FleetRef = m_FleetRef
End Property

Public Property Let FleetRef(ByVal vNewValue As String)
    m_FleetRef = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Function CheckNordicFleetWarranty56(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicFleetWarranty56 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicFleetWarranty56 = "REFER"
        Case cAmount > cLimit
            CheckNordicFleetWarranty56 = "REVIEW"
        Case Else
            CheckNordicFleetWarranty56 = "OK"
    End Select
End Function

Private Function LoadNordicFleetWarranty(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_FLEET_WARRANTY WHERE WARRANTY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicFleetWarranty = False
    Else
        m_WarrantyNo = rs.Fields("WARRANTY_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadNordicFleetWarranty = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicFleetWarranty", Err.Number, Err.Description
    LoadNordicFleetWarranty = False
End Function

Public Function CheckNordicFleetWarranty48(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicFleetWarranty48 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicFleetWarranty48 = "REFER"
        Case cAmount > cLimit
            CheckNordicFleetWarranty48 = "REVIEW"
        Case Else
            CheckNordicFleetWarranty48 = "OK"
    End Select
End Function

