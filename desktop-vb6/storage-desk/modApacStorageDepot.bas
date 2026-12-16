Attribute VB_Name = "modApacStorageDepot"
Option Explicit

' Module modApacStorageDepot - shared helpers for apac storage depot

Private Const MAX_APAC_STORAGE_DEPOT As Long = 500
Private m_DepotNo As String
Private m_StorageRef As String
Private m_CargoClass As String
Private m_TaxAmount As String
Private m_Remarks As String
Private m_Priority As String
Private m_StatusCode As String
Private m_ContactEmail As String

Public Function CheckApacStorageDepot90(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacStorageDepot90 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacStorageDepot90 = "REFER"
        Case cAmount > cLimit
            CheckApacStorageDepot90 = "REVIEW"
        Case Else
            CheckApacStorageDepot90 = "OK"
    End Select
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function CheckApacStorageDepot74(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacStorageDepot74 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacStorageDepot74 = "REFER"
        Case cAmount > cLimit
            CheckApacStorageDepot74 = "REVIEW"
        Case Else
            CheckApacStorageDepot74 = "OK"
    End Select
End Function

Public Function FormatStorageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef = ""
        Exit Function
    End If
    FormatStorageRef = Trim$(CStr(v))
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

Public Function CheckApacStorageDepot94(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacStorageDepot94 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacStorageDepot94 = "REFER"
        Case cAmount > cLimit
            CheckApacStorageDepot94 = "REVIEW"
        Case Else
            CheckApacStorageDepot94 = "OK"
    End Select
End Function

Public Function CheckApacStorageDepot49(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacStorageDepot49 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacStorageDepot49 = "REFER"
        Case cAmount > cLimit
            CheckApacStorageDepot49 = "REVIEW"
        Case Else
            CheckApacStorageDepot49 = "OK"
    End Select
End Function

Public Function CheckApacStorageDepot43(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacStorageDepot43 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacStorageDepot43 = "REFER"
        Case cAmount > cLimit
            CheckApacStorageDepot43 = "REVIEW"
        Case Else
            CheckApacStorageDepot43 = "OK"
    End Select
End Function

Public Function CheckApacStorageDepot63(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacStorageDepot63 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacStorageDepot63 = "REFER"
        Case cAmount > cLimit
            CheckApacStorageDepot63 = "REVIEW"
        Case Else
            CheckApacStorageDepot63 = "OK"
    End Select
End Function

Private Function LoadApacStorageDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_STORAGE_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacStorageDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadApacStorageDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacStorageDepot", Err.Number, Err.Description
    LoadApacStorageDepot = False
End Function

Private Function LoadApacStorageDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_STORAGE_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacStorageDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadApacStorageDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacStorageDepot2", Err.Number, Err.Description
    LoadApacStorageDepot2 = False
End Function

Private Function LoadApacStorageDepot3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_STORAGE_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacStorageDepot3 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadApacStorageDepot3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacStorageDepot3", Err.Number, Err.Description
    LoadApacStorageDepot3 = False
End Function

