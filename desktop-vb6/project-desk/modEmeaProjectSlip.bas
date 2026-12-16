Attribute VB_Name = "modEmeaProjectSlip"
Option Explicit

' Module modEmeaProjectSlip - shared helpers for emea project slip

Private Const MAX_EMEA_PROJECT_SLIP As Long = 5000
Private m_SlipNo As String
Private m_ProjectRef As String
Private m_CurrencyCode As String
Private m_Quantity As String
Private m_PortOfLoading As String
Private m_CreatedBy As String
Private m_LineCount As String
Private m_InsuredName As String

Private Function LoadEmeaProjectSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_PROJECT_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaProjectSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadEmeaProjectSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaProjectSlip", Err.Number, Err.Description
    LoadEmeaProjectSlip = False
End Function

Public Function CheckEmeaProjectSlip6(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaProjectSlip6 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaProjectSlip6 = "REFER"
        Case cAmount > cLimit
            CheckEmeaProjectSlip6 = "REVIEW"
        Case Else
            CheckEmeaProjectSlip6 = "OK"
    End Select
End Function

Private Function LoadEmeaProjectSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_PROJECT_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaProjectSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadEmeaProjectSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaProjectSlip2", Err.Number, Err.Description
    LoadEmeaProjectSlip2 = False
End Function

Public Function FormatProjectRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatProjectRef = ""
        Exit Function
    End If
    FormatProjectRef = Trim$(CStr(v))
End Function

Private Function LoadEmeaProjectSlip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_PROJECT_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaProjectSlip3 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadEmeaProjectSlip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaProjectSlip3", Err.Number, Err.Description
    LoadEmeaProjectSlip3 = False
End Function

