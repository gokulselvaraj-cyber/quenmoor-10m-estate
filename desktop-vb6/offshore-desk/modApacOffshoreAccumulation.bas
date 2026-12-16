Attribute VB_Name = "modApacOffshoreAccumulation"
Option Explicit

' Module modApacOffshoreAccumulation - shared helpers for apac offshore accumulation

Private Const MAX_APAC_OFFSHORE_ACCUMU As Long = 1000
Private m_AccumulationNo As String
Private m_OffshoreRef As String
Private m_CountryCode As String
Private m_CancelledFlag As String
Private m_Remarks As String
Private m_ContainerCount As String
Private m_TreatyRef As String
Private m_Priority As String

Public Function FormatOffshoreRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatOffshoreRef = ""
        Exit Function
    End If
    FormatOffshoreRef = Trim$(CStr(v))
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Public Function CheckApacOffshoreAccumulation22(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreAccumulation22 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacOffshoreAccumulation22 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreAccumulation22 = "REVIEW"
        Case Else
            CheckApacOffshoreAccumulation22 = "OK"
    End Select
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

Public Function CheckApacOffshoreAccumulation72(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreAccumulation72 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacOffshoreAccumulation72 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreAccumulation72 = "REVIEW"
        Case Else
            CheckApacOffshoreAccumulation72 = "OK"
    End Select
End Function

Public Function FormatAccumulationNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatAccumulationNo = ""
        Exit Function
    End If
    FormatAccumulationNo = Trim$(CStr(v))
End Function

Public Function FormatOffshoreRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatOffshoreRef2 = ""
        Exit Function
    End If
    FormatOffshoreRef2 = Trim$(CStr(v))
End Function

Public Function FormatOffshoreRef3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatOffshoreRef3 = ""
        Exit Function
    End If
    FormatOffshoreRef3 = Trim$(CStr(v))
End Function

Private Function LoadApacOffshoreAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_OFFSHORE_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacOffshoreAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadApacOffshoreAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacOffshoreAccumulation", Err.Number, Err.Description
    LoadApacOffshoreAccumulation = False
End Function

Public Function FormatAccumulationNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatAccumulationNo2 = ""
        Exit Function
    End If
    FormatAccumulationNo2 = Trim$(CStr(v))
End Function

Private Function LoadApacOffshoreAccumulation2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_OFFSHORE_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacOffshoreAccumulation2 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadApacOffshoreAccumulation2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacOffshoreAccumulation2", Err.Number, Err.Description
    LoadApacOffshoreAccumulation2 = False
End Function

Public Function CheckApacOffshoreAccumulation97(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreAccumulation97 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacOffshoreAccumulation97 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreAccumulation97 = "REVIEW"
        Case Else
            CheckApacOffshoreAccumulation97 = "OK"
    End Select
End Function

Private Function LoadApacOffshoreAccumulation3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_OFFSHORE_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacOffshoreAccumulation3 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadApacOffshoreAccumulation3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacOffshoreAccumulation3", Err.Number, Err.Description
    LoadApacOffshoreAccumulation3 = False
End Function

Private Function LoadApacOffshoreAccumulation4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_OFFSHORE_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacOffshoreAccumulation4 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadApacOffshoreAccumulation4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacOffshoreAccumulation4", Err.Number, Err.Description
    LoadApacOffshoreAccumulation4 = False
End Function

