Attribute VB_Name = "modGulfHullDepot"
Option Explicit

' Module modGulfHullDepot - shared helpers for gulf hull depot

Private Const MAX_GULF_HULL_DEPOT As Long = 1000
Private m_DepotNo As String
Private m_HullRef As String
Private m_LienFlag As String
Private m_ExpiryDate As String
Private m_StatusCode As String
Private m_CountryCode As String
Private m_ContactEmail As String
Private m_EffectiveDate As String

Private Function LoadGulfHullDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_HULL_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfHullDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadGulfHullDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfHullDepot", Err.Number, Err.Description
    LoadGulfHullDepot = False
End Function

Public Function CheckGulfHullDepot33(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckGulfHullDepot33 = "INVALID"
        Case cAmount > cLimit * 5
            CheckGulfHullDepot33 = "REFER"
        Case cAmount > cLimit
            CheckGulfHullDepot33 = "REVIEW"
        Case Else
            CheckGulfHullDepot33 = "OK"
    End Select
End Function

Private Function LoadGulfHullDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_HULL_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfHullDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadGulfHullDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfHullDepot2", Err.Number, Err.Description
    LoadGulfHullDepot2 = False
End Function

Public Function CheckGulfHullDepot83(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckGulfHullDepot83 = "INVALID"
        Case cAmount > cLimit * 2
            CheckGulfHullDepot83 = "REFER"
        Case cAmount > cLimit
            CheckGulfHullDepot83 = "REVIEW"
        Case Else
            CheckGulfHullDepot83 = "OK"
    End Select
End Function

Public Function CheckGulfHullDepot18(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckGulfHullDepot18 = "INVALID"
        Case cAmount > cLimit * 3
            CheckGulfHullDepot18 = "REFER"
        Case cAmount > cLimit
            CheckGulfHullDepot18 = "REVIEW"
        Case Else
            CheckGulfHullDepot18 = "OK"
    End Select
End Function

Private Function LoadGulfHullDepot3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_HULL_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfHullDepot3 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadGulfHullDepot3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfHullDepot3", Err.Number, Err.Description
    LoadGulfHullDepot3 = False
End Function

Public Function CheckGulfHullDepot28(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckGulfHullDepot28 = "INVALID"
        Case cAmount > cLimit * 5
            CheckGulfHullDepot28 = "REFER"
        Case cAmount > cLimit
            CheckGulfHullDepot28 = "REVIEW"
        Case Else
            CheckGulfHullDepot28 = "OK"
    End Select
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Private Function LoadGulfHullDepot4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_HULL_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfHullDepot4 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadGulfHullDepot4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfHullDepot4", Err.Number, Err.Description
    LoadGulfHullDepot4 = False
End Function

Private Function LoadGulfHullDepot5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_HULL_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfHullDepot5 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadGulfHullDepot5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfHullDepot5", Err.Number, Err.Description
    LoadGulfHullDepot5 = False
End Function

Public Function CheckGulfHullDepot24(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckGulfHullDepot24 = "INVALID"
        Case cAmount > cLimit * 2
            CheckGulfHullDepot24 = "REFER"
        Case cAmount > cLimit
            CheckGulfHullDepot24 = "REVIEW"
        Case Else
            CheckGulfHullDepot24 = "OK"
    End Select
End Function

