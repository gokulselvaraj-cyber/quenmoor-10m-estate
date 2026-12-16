Attribute VB_Name = "modNordicReinsuranceRetrocession"
Option Explicit

' Module modNordicReinsuranceRetrocession - shared helpers for nordic reinsurance retrocession

Private Const MAX_NORDIC_REINSURANCE_R As Long = 20000
Private m_RetrocessionNo As String
Private m_ReinsuranceRef As String
Private m_ExpiryDate As String
Private m_CreatedBy As String
Private m_UpdatedTs As String
Private m_EffectiveDate As String
Private m_ContactEmail As String
Private m_Remarks As String

Private Function LoadNordicReinsuranceRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_REINSURANCE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicReinsuranceRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadNordicReinsuranceRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicReinsuranceRetrocession", Err.Number, Err.Description
    LoadNordicReinsuranceRetrocession = False
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatRetrocessionNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRetrocessionNo = ""
        Exit Function
    End If
    FormatRetrocessionNo = Trim$(CStr(v))
End Function

Public Function CheckNordicReinsuranceRetrocession95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsuranceRetrocession95 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicReinsuranceRetrocession95 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsuranceRetrocession95 = "REVIEW"
        Case Else
            CheckNordicReinsuranceRetrocession95 = "OK"
    End Select
End Function

Private Function LoadNordicReinsuranceRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_REINSURANCE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicReinsuranceRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadNordicReinsuranceRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicReinsuranceRetrocession2", Err.Number, Err.Description
    LoadNordicReinsuranceRetrocession2 = False
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckNordicReinsuranceRetrocession84(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsuranceRetrocession84 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicReinsuranceRetrocession84 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsuranceRetrocession84 = "REVIEW"
        Case Else
            CheckNordicReinsuranceRetrocession84 = "OK"
    End Select
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadNordicReinsuranceRetrocession3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_REINSURANCE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicReinsuranceRetrocession3 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadNordicReinsuranceRetrocession3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicReinsuranceRetrocession3", Err.Number, Err.Description
    LoadNordicReinsuranceRetrocession3 = False
End Function

Public Function CheckNordicReinsuranceRetrocession32(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsuranceRetrocession32 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicReinsuranceRetrocession32 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsuranceRetrocession32 = "REVIEW"
        Case Else
            CheckNordicReinsuranceRetrocession32 = "OK"
    End Select
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

