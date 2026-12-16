Attribute VB_Name = "modNordicReinsuranceDepot"
Option Explicit

' Module modNordicReinsuranceDepot - shared helpers for nordic reinsurance depot

Private Const MAX_NORDIC_REINSURANCE_D As Long = 20000
Private m_DepotNo As String
Private m_ReinsuranceRef As String
Private m_LineCount As String
Private m_VoyageRef As String
Private m_InsuredName As String
Private m_CountryCode As String
Private m_Quantity As String
Private m_UpdatedTs As String

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function CheckNordicReinsuranceDepot25(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsuranceDepot25 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicReinsuranceDepot25 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsuranceDepot25 = "REVIEW"
        Case Else
            CheckNordicReinsuranceDepot25 = "OK"
    End Select
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function CheckNordicReinsuranceDepot38(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsuranceDepot38 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicReinsuranceDepot38 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsuranceDepot38 = "REVIEW"
        Case Else
            CheckNordicReinsuranceDepot38 = "OK"
    End Select
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function CheckNordicReinsuranceDepot68(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsuranceDepot68 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicReinsuranceDepot68 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsuranceDepot68 = "REVIEW"
        Case Else
            CheckNordicReinsuranceDepot68 = "OK"
    End Select
End Function

Public Function FormatDepotNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDepotNo = ""
        Exit Function
    End If
    FormatDepotNo = Trim$(CStr(v))
End Function

Public Function FormatCountryCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode2 = ""
        Exit Function
    End If
    FormatCountryCode2 = Trim$(CStr(v))
End Function

Private Function LoadNordicReinsuranceDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_REINSURANCE_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicReinsuranceDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadNordicReinsuranceDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicReinsuranceDepot", Err.Number, Err.Description
    LoadNordicReinsuranceDepot = False
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Public Function CheckNordicReinsuranceDepot59(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsuranceDepot59 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicReinsuranceDepot59 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsuranceDepot59 = "REVIEW"
        Case Else
            CheckNordicReinsuranceDepot59 = "OK"
    End Select
End Function

Public Function FormatPriority2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority2 = ""
        Exit Function
    End If
    FormatPriority2 = Trim$(CStr(v))
End Function

Private Function LoadNordicReinsuranceDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_REINSURANCE_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicReinsuranceDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadNordicReinsuranceDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicReinsuranceDepot2", Err.Number, Err.Description
    LoadNordicReinsuranceDepot2 = False
End Function

Private Function LoadNordicReinsuranceDepot3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_REINSURANCE_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicReinsuranceDepot3 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadNordicReinsuranceDepot3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicReinsuranceDepot3", Err.Number, Err.Description
    LoadNordicReinsuranceDepot3 = False
End Function

Private Function LoadNordicReinsuranceDepot4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_REINSURANCE_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicReinsuranceDepot4 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadNordicReinsuranceDepot4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicReinsuranceDepot4", Err.Number, Err.Description
    LoadNordicReinsuranceDepot4 = False
End Function

