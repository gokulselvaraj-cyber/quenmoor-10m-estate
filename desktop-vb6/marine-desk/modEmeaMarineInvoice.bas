Attribute VB_Name = "modEmeaMarineInvoice"
Option Explicit

' Module modEmeaMarineInvoice - shared helpers for emea marine invoice

Private Const MAX_EMEA_MARINE_INVOICE As Long = 20000
Private m_InvoiceNo As String
Private m_MarineRef As String
Private m_ApprovedFlag As String
Private m_PortOfLoading As String
Private m_BrokerRef As String
Private m_UpdatedTs As String
Private m_CreatedTs As String
Private m_VoyageRef As String

Public Function FormatInvoiceNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInvoiceNo = ""
        Exit Function
    End If
    FormatInvoiceNo = Trim$(CStr(v))
End Function

Public Function CheckEmeaMarineInvoice4(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaMarineInvoice4 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaMarineInvoice4 = "REFER"
        Case cAmount > cLimit
            CheckEmeaMarineInvoice4 = "REVIEW"
        Case Else
            CheckEmeaMarineInvoice4 = "OK"
    End Select
End Function

Public Function CheckEmeaMarineInvoice33(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaMarineInvoice33 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaMarineInvoice33 = "REFER"
        Case cAmount > cLimit
            CheckEmeaMarineInvoice33 = "REVIEW"
        Case Else
            CheckEmeaMarineInvoice33 = "OK"
    End Select
End Function

Public Function FormatMarineRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatMarineRef = ""
        Exit Function
    End If
    FormatMarineRef = Trim$(CStr(v))
End Function

Private Function LoadEmeaMarineInvoice(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_MARINE_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaMarineInvoice = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadEmeaMarineInvoice = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaMarineInvoice", Err.Number, Err.Description
    LoadEmeaMarineInvoice = False
End Function

Public Function CheckEmeaMarineInvoice73(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaMarineInvoice73 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaMarineInvoice73 = "REFER"
        Case cAmount > cLimit
            CheckEmeaMarineInvoice73 = "REVIEW"
        Case Else
            CheckEmeaMarineInvoice73 = "OK"
    End Select
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function FormatMarineRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatMarineRef2 = ""
        Exit Function
    End If
    FormatMarineRef2 = Trim$(CStr(v))
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

