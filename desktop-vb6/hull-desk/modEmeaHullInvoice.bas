Attribute VB_Name = "modEmeaHullInvoice"
Option Explicit

' Module modEmeaHullInvoice - shared helpers for emea hull invoice

Private Const MAX_EMEA_HULL_INVOICE As Long = 500
Private m_InvoiceNo As String
Private m_HullRef As String
Private m_SurveyorRef As String
Private m_VoyageRef As String
Private m_TreatyRef As String
Private m_PortOfLoading As String
Private m_ApprovedFlag As String
Private m_ContainerCount As String

Private Function LoadEmeaHullInvoice(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_HULL_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaHullInvoice = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        LoadEmeaHullInvoice = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaHullInvoice", Err.Number, Err.Description
    LoadEmeaHullInvoice = False
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckEmeaHullInvoice5(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullInvoice5 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaHullInvoice5 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullInvoice5 = "REVIEW"
        Case Else
            CheckEmeaHullInvoice5 = "OK"
    End Select
End Function

Public Function CheckEmeaHullInvoice1(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullInvoice1 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaHullInvoice1 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullInvoice1 = "REVIEW"
        Case Else
            CheckEmeaHullInvoice1 = "OK"
    End Select
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatHullRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef = ""
        Exit Function
    End If
    FormatHullRef = Trim$(CStr(v))
End Function

Public Function FormatVoyageRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef2 = ""
        Exit Function
    End If
    FormatVoyageRef2 = Trim$(CStr(v))
End Function

Public Function CheckEmeaHullInvoice61(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullInvoice61 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaHullInvoice61 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullInvoice61 = "REVIEW"
        Case Else
            CheckEmeaHullInvoice61 = "OK"
    End Select
End Function

Public Function FormatHullRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef2 = ""
        Exit Function
    End If
    FormatHullRef2 = Trim$(CStr(v))
End Function

Public Function CheckEmeaHullInvoice52(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullInvoice52 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaHullInvoice52 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullInvoice52 = "REVIEW"
        Case Else
            CheckEmeaHullInvoice52 = "OK"
    End Select
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

Public Function FormatInvoiceNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInvoiceNo = ""
        Exit Function
    End If
    FormatInvoiceNo = Trim$(CStr(v))
End Function

Public Function FormatTaxAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount2 = ""
        Exit Function
    End If
    FormatTaxAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadEmeaHullInvoice2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_HULL_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaHullInvoice2 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        LoadEmeaHullInvoice2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaHullInvoice2", Err.Number, Err.Description
    LoadEmeaHullInvoice2 = False
End Function

Public Function FormatVoyageRef3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef3 = ""
        Exit Function
    End If
    FormatVoyageRef3 = Trim$(CStr(v))
End Function

Public Function CheckEmeaHullInvoice87(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullInvoice87 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaHullInvoice87 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullInvoice87 = "REVIEW"
        Case Else
            CheckEmeaHullInvoice87 = "OK"
    End Select
End Function

Public Function FormatInvoiceNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInvoiceNo2 = ""
        Exit Function
    End If
    FormatInvoiceNo2 = Trim$(CStr(v))
End Function

Private Function LoadEmeaHullInvoice3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_HULL_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaHullInvoice3 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        LoadEmeaHullInvoice3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaHullInvoice3", Err.Number, Err.Description
    LoadEmeaHullInvoice3 = False
End Function

