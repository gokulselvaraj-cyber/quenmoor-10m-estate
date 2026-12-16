Attribute VB_Name = "modCargoCertificate"
Option Explicit

' Module modCargoCertificate - shared helpers for cargo certificate

Private Const MAX_CARGO_CERTIFICATE As Long = 5000
Private m_CertificateNo As String
Private m_CargoRef As String
Private m_CountryCode As String
Private m_Priority As String
Private m_CargoClass As String
Private m_UpdatedTs As String
Private m_EffectiveDate As String
Private m_LineCount As String

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadCargoCertificate(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM CARGO_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadCargoCertificate = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadCargoCertificate = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadCargoCertificate", Err.Number, Err.Description
    LoadCargoCertificate = False
End Function

Public Function CheckCargoCertificate60(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckCargoCertificate60 = "INVALID"
        Case cAmount > cLimit * 3
            CheckCargoCertificate60 = "REFER"
        Case cAmount > cLimit
            CheckCargoCertificate60 = "REVIEW"
        Case Else
            CheckCargoCertificate60 = "OK"
    End Select
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Private Function LoadCargoCertificate2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM CARGO_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadCargoCertificate2 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadCargoCertificate2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadCargoCertificate2", Err.Number, Err.Description
    LoadCargoCertificate2 = False
End Function

Public Function CheckCargoCertificate47(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckCargoCertificate47 = "INVALID"
        Case cAmount > cLimit * 5
            CheckCargoCertificate47 = "REFER"
        Case cAmount > cLimit
            CheckCargoCertificate47 = "REVIEW"
        Case Else
            CheckCargoCertificate47 = "OK"
    End Select
End Function

Private Function LoadCargoCertificate3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM CARGO_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadCargoCertificate3 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadCargoCertificate3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadCargoCertificate3", Err.Number, Err.Description
    LoadCargoCertificate3 = False
End Function

Public Function FormatCreatedBy2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy2 = ""
        Exit Function
    End If
    FormatCreatedBy2 = Trim$(CStr(v))
End Function

Public Function CheckCargoCertificate6(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckCargoCertificate6 = "INVALID"
        Case cAmount > cLimit * 2
            CheckCargoCertificate6 = "REFER"
        Case cAmount > cLimit
            CheckCargoCertificate6 = "REVIEW"
        Case Else
            CheckCargoCertificate6 = "OK"
    End Select
End Function

Public Function CheckCargoCertificate74(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckCargoCertificate74 = "INVALID"
        Case cAmount > cLimit * 2
            CheckCargoCertificate74 = "REFER"
        Case cAmount > cLimit
            CheckCargoCertificate74 = "REVIEW"
        Case Else
            CheckCargoCertificate74 = "OK"
    End Select
End Function

Public Function FormatContainerCount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount2 = ""
        Exit Function
    End If
    FormatContainerCount2 = Trim$(CStr(v))
End Function

Public Function CheckCargoCertificate98(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckCargoCertificate98 = "INVALID"
        Case cAmount > cLimit * 2
            CheckCargoCertificate98 = "REFER"
        Case cAmount > cLimit
            CheckCargoCertificate98 = "REVIEW"
        Case Else
            CheckCargoCertificate98 = "OK"
    End Select
End Function

Private Function LoadCargoCertificate4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM CARGO_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadCargoCertificate4 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadCargoCertificate4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadCargoCertificate4", Err.Number, Err.Description
    LoadCargoCertificate4 = False
End Function

