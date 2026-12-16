Attribute VB_Name = "modAmerReinsuranceRetrocession"
Option Explicit

' Module modAmerReinsuranceRetrocession - shared helpers for amer reinsurance retrocession

Private Const MAX_AMER_REINSURANCE_RET As Long = 20000
Private m_RetrocessionNo As String
Private m_ReinsuranceRef As String
Private m_ReserveAmount As String
Private m_Remarks As String
Private m_NetAmount As String
Private m_TaxAmount As String
Private m_ApprovedFlag As String
Private m_ContainerCount As String

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckAmerReinsuranceRetrocession61(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerReinsuranceRetrocession61 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerReinsuranceRetrocession61 = "REFER"
        Case cAmount > cLimit
            CheckAmerReinsuranceRetrocession61 = "REVIEW"
        Case Else
            CheckAmerReinsuranceRetrocession61 = "OK"
    End Select
End Function

Private Function LoadAmerReinsuranceRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_REINSURANCE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerReinsuranceRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        LoadAmerReinsuranceRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerReinsuranceRetrocession", Err.Number, Err.Description
    LoadAmerReinsuranceRetrocession = False
End Function

Public Function CheckAmerReinsuranceRetrocession612(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerReinsuranceRetrocession612 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerReinsuranceRetrocession612 = "REFER"
        Case cAmount > cLimit
            CheckAmerReinsuranceRetrocession612 = "REVIEW"
        Case Else
            CheckAmerReinsuranceRetrocession612 = "OK"
    End Select
End Function

Public Function FormatReinsuranceRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReinsuranceRef = ""
        Exit Function
    End If
    FormatReinsuranceRef = Trim$(CStr(v))
End Function

Public Function CheckAmerReinsuranceRetrocession32(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerReinsuranceRetrocession32 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerReinsuranceRetrocession32 = "REFER"
        Case cAmount > cLimit
            CheckAmerReinsuranceRetrocession32 = "REVIEW"
        Case Else
            CheckAmerReinsuranceRetrocession32 = "OK"
    End Select
End Function

Private Function LoadAmerReinsuranceRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_REINSURANCE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerReinsuranceRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        LoadAmerReinsuranceRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerReinsuranceRetrocession2", Err.Number, Err.Description
    LoadAmerReinsuranceRetrocession2 = False
End Function

