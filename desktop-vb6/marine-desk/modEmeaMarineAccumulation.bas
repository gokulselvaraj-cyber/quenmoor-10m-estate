Attribute VB_Name = "modEmeaMarineAccumulation"
Option Explicit

' Module modEmeaMarineAccumulation - shared helpers for emea marine accumulation

Private Const MAX_EMEA_MARINE_ACCUMULA As Long = 5000
Private m_AccumulationNo As String
Private m_MarineRef As String
Private m_Quantity As String
Private m_TreatyRef As String
Private m_CreatedBy As String
Private m_SettlementDate As String
Private m_TaxAmount As String
Private m_PerilCode As String

Public Function CheckEmeaMarineAccumulation40(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaMarineAccumulation40 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaMarineAccumulation40 = "REFER"
        Case cAmount > cLimit
            CheckEmeaMarineAccumulation40 = "REVIEW"
        Case Else
            CheckEmeaMarineAccumulation40 = "OK"
    End Select
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadEmeaMarineAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_MARINE_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaMarineAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadEmeaMarineAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaMarineAccumulation", Err.Number, Err.Description
    LoadEmeaMarineAccumulation = False
End Function

Private Function LoadEmeaMarineAccumulation2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_MARINE_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaMarineAccumulation2 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadEmeaMarineAccumulation2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaMarineAccumulation2", Err.Number, Err.Description
    LoadEmeaMarineAccumulation2 = False
End Function

Public Function CheckEmeaMarineAccumulation69(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaMarineAccumulation69 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaMarineAccumulation69 = "REFER"
        Case cAmount > cLimit
            CheckEmeaMarineAccumulation69 = "REVIEW"
        Case Else
            CheckEmeaMarineAccumulation69 = "OK"
    End Select
End Function

Private Function LoadEmeaMarineAccumulation3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_MARINE_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaMarineAccumulation3 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadEmeaMarineAccumulation3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaMarineAccumulation3", Err.Number, Err.Description
    LoadEmeaMarineAccumulation3 = False
End Function

