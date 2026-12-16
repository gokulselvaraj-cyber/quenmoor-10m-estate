Attribute VB_Name = "modNordicLiabilityAccumulation"
Option Explicit

' Module modNordicLiabilityAccumulation - shared helpers for nordic liability accumulation

Private Const MAX_NORDIC_LIABILITY_ACC As Long = 500
Private m_AccumulationNo As String
Private m_LiabilityRef As String
Private m_ApprovedFlag As String
Private m_SettlementDate As String
Private m_Quantity As String
Private m_CountryCode As String
Private m_LienFlag As String
Private m_PortOfLoading As String

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadNordicLiabilityAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_LIABILITY_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicLiabilityAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadNordicLiabilityAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicLiabilityAccumulation", Err.Number, Err.Description
    LoadNordicLiabilityAccumulation = False
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function CheckNordicLiabilityAccumulation61(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicLiabilityAccumulation61 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicLiabilityAccumulation61 = "REFER"
        Case cAmount > cLimit
            CheckNordicLiabilityAccumulation61 = "REVIEW"
        Case Else
            CheckNordicLiabilityAccumulation61 = "OK"
    End Select
End Function

Private Function LoadNordicLiabilityAccumulation2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_LIABILITY_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicLiabilityAccumulation2 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadNordicLiabilityAccumulation2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicLiabilityAccumulation2", Err.Number, Err.Description
    LoadNordicLiabilityAccumulation2 = False
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function FormatInsuredName2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName2 = ""
        Exit Function
    End If
    FormatInsuredName2 = Trim$(CStr(v))
End Function

Private Function LoadNordicLiabilityAccumulation3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_LIABILITY_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicLiabilityAccumulation3 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadNordicLiabilityAccumulation3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicLiabilityAccumulation3", Err.Number, Err.Description
    LoadNordicLiabilityAccumulation3 = False
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Private Function LoadNordicLiabilityAccumulation4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_LIABILITY_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicLiabilityAccumulation4 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadNordicLiabilityAccumulation4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicLiabilityAccumulation4", Err.Number, Err.Description
    LoadNordicLiabilityAccumulation4 = False
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Private Function LoadNordicLiabilityAccumulation5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_LIABILITY_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicLiabilityAccumulation5 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadNordicLiabilityAccumulation5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicLiabilityAccumulation5", Err.Number, Err.Description
    LoadNordicLiabilityAccumulation5 = False
End Function

Public Function FormatQuantity2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity2 = ""
        Exit Function
    End If
    FormatQuantity2 = Trim$(CStr(v))
End Function

Public Function FormatInsuredName3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName3 = ""
        Exit Function
    End If
    FormatInsuredName3 = Trim$(CStr(v))
End Function

Public Function FormatInsuredName4(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName4 = ""
        Exit Function
    End If
    FormatInsuredName4 = Trim$(CStr(v))
End Function

Public Function FormatApprovedFlag2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag2 = ""
        Exit Function
    End If
    FormatApprovedFlag2 = Trim$(CStr(v))
End Function

