Attribute VB_Name = "modNordicHullSlip"
Option Explicit

' Module modNordicHullSlip - shared helpers for nordic hull slip

Private Const MAX_NORDIC_HULL_SLIP As Long = 20000
Private m_SlipNo As String
Private m_HullRef As String
Private m_GrossAmount As String
Private m_Remarks As String
Private m_InsuredName As String
Private m_BrokerRef As String
Private m_PortOfDischarge As String
Private m_Quantity As String

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatPortOfDischarge2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge2 = ""
        Exit Function
    End If
    FormatPortOfDischarge2 = Trim$(CStr(v))
End Function

Public Function FormatSlipNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSlipNo = ""
        Exit Function
    End If
    FormatSlipNo = Trim$(CStr(v))
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Private Function LoadNordicHullSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_HULL_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicHullSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadNordicHullSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicHullSlip", Err.Number, Err.Description
    LoadNordicHullSlip = False
End Function

Public Function FormatSlipNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSlipNo2 = ""
        Exit Function
    End If
    FormatSlipNo2 = Trim$(CStr(v))
End Function

Public Function CheckNordicHullSlip76(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullSlip76 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicHullSlip76 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullSlip76 = "REVIEW"
        Case Else
            CheckNordicHullSlip76 = "OK"
    End Select
End Function

Public Function FormatBrokerRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef2 = ""
        Exit Function
    End If
    FormatBrokerRef2 = Trim$(CStr(v))
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Private Function LoadNordicHullSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_HULL_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicHullSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadNordicHullSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicHullSlip2", Err.Number, Err.Description
    LoadNordicHullSlip2 = False
End Function

