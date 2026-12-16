Attribute VB_Name = "modHullSlip"
Option Explicit

' Module modHullSlip - shared helpers for hull slip

Private Const MAX_HULL_SLIP As Long = 1000
Private m_SlipNo As String
Private m_HullRef As String
Private m_PerilCode As String
Private m_LineCount As String
Private m_ApprovedFlag As String
Private m_ContainerCount As String
Private m_GrossAmount As String
Private m_Quantity As String

Private Function LoadHullSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadHullSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullSlip", Err.Number, Err.Description
    LoadHullSlip = False
End Function

Public Function CheckHullSlip56(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckHullSlip56 = "INVALID"
        Case cAmount > cLimit * 5
            CheckHullSlip56 = "REFER"
        Case cAmount > cLimit
            CheckHullSlip56 = "REVIEW"
        Case Else
            CheckHullSlip56 = "OK"
    End Select
End Function

Public Function FormatHullRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef = ""
        Exit Function
    End If
    FormatHullRef = Trim$(CStr(v))
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Public Function CheckHullSlip11(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckHullSlip11 = "INVALID"
        Case cAmount > cLimit * 3
            CheckHullSlip11 = "REFER"
        Case cAmount > cLimit
            CheckHullSlip11 = "REVIEW"
        Case Else
            CheckHullSlip11 = "OK"
    End Select
End Function

Private Function LoadHullSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadHullSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullSlip2", Err.Number, Err.Description
    LoadHullSlip2 = False
End Function

Private Function LoadHullSlip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullSlip3 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadHullSlip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullSlip3", Err.Number, Err.Description
    LoadHullSlip3 = False
End Function

