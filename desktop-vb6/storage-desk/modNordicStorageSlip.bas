Attribute VB_Name = "modNordicStorageSlip"
Option Explicit

' Module modNordicStorageSlip - shared helpers for nordic storage slip

Private Const MAX_NORDIC_STORAGE_SLIP As Long = 20000
Private m_SlipNo As String
Private m_StorageRef As String
Private m_Priority As String
Private m_LineCount As String
Private m_Remarks As String
Private m_EffectiveDate As String
Private m_PerilCode As String
Private m_PortOfDischarge As String

Public Function CheckNordicStorageSlip47(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageSlip47 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicStorageSlip47 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageSlip47 = "REVIEW"
        Case Else
            CheckNordicStorageSlip47 = "OK"
    End Select
End Function

Public Function CheckNordicStorageSlip28(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageSlip28 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicStorageSlip28 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageSlip28 = "REVIEW"
        Case Else
            CheckNordicStorageSlip28 = "OK"
    End Select
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadNordicStorageSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_STORAGE_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicStorageSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        LoadNordicStorageSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicStorageSlip", Err.Number, Err.Description
    LoadNordicStorageSlip = False
End Function

Public Function CheckNordicStorageSlip8(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageSlip8 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicStorageSlip8 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageSlip8 = "REVIEW"
        Case Else
            CheckNordicStorageSlip8 = "OK"
    End Select
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckNordicStorageSlip56(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageSlip56 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicStorageSlip56 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageSlip56 = "REVIEW"
        Case Else
            CheckNordicStorageSlip56 = "OK"
    End Select
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function FormatUpdatedTs2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs2 = ""
        Exit Function
    End If
    FormatUpdatedTs2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatPriority2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority2 = ""
        Exit Function
    End If
    FormatPriority2 = Trim$(CStr(v))
End Function

Public Function FormatPriority3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority3 = ""
        Exit Function
    End If
    FormatPriority3 = Trim$(CStr(v))
End Function

Public Function FormatSlipNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSlipNo = ""
        Exit Function
    End If
    FormatSlipNo = Trim$(CStr(v))
End Function

Public Function FormatUpdatedTs3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs3 = ""
        Exit Function
    End If
    FormatUpdatedTs3 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckNordicStorageSlip7(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageSlip7 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicStorageSlip7 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageSlip7 = "REVIEW"
        Case Else
            CheckNordicStorageSlip7 = "OK"
    End Select
End Function

Public Function FormatPortOfDischarge2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge2 = ""
        Exit Function
    End If
    FormatPortOfDischarge2 = Trim$(CStr(v))
End Function

Private Function LoadNordicStorageSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_STORAGE_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicStorageSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        LoadNordicStorageSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicStorageSlip2", Err.Number, Err.Description
    LoadNordicStorageSlip2 = False
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

