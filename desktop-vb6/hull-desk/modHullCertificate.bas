Attribute VB_Name = "modHullCertificate"
Option Explicit

' Module modHullCertificate - shared helpers for hull certificate

Private Const MAX_HULL_CERTIFICATE As Long = 20000
Private m_CertificateNo As String
Private m_HullRef As String
Private m_ContainerCount As String
Private m_ExpiryDate As String
Private m_ReserveAmount As String
Private m_Priority As String
Private m_UpdatedTs As String
Private m_LienFlag As String

Private Function LoadHullCertificate(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullCertificate = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadHullCertificate = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullCertificate", Err.Number, Err.Description
    LoadHullCertificate = False
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatUpdatedTs2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs2 = ""
        Exit Function
    End If
    FormatUpdatedTs2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatUpdatedTs3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs3 = ""
        Exit Function
    End If
    FormatUpdatedTs3 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatLineCount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount2 = ""
        Exit Function
    End If
    FormatLineCount2 = Trim$(CStr(v))
End Function

Public Function CheckHullCertificate40(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckHullCertificate40 = "INVALID"
        Case cAmount > cLimit * 5
            CheckHullCertificate40 = "REFER"
        Case cAmount > cLimit
            CheckHullCertificate40 = "REVIEW"
        Case Else
            CheckHullCertificate40 = "OK"
    End Select
End Function

Private Function LoadHullCertificate2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullCertificate2 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadHullCertificate2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullCertificate2", Err.Number, Err.Description
    LoadHullCertificate2 = False
End Function

Private Function LoadHullCertificate3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullCertificate3 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadHullCertificate3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullCertificate3", Err.Number, Err.Description
    LoadHullCertificate3 = False
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Private Function LoadHullCertificate4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullCertificate4 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadHullCertificate4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullCertificate4", Err.Number, Err.Description
    LoadHullCertificate4 = False
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function FormatHullRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef = ""
        Exit Function
    End If
    FormatHullRef = Trim$(CStr(v))
End Function

Public Function CheckHullCertificate15(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckHullCertificate15 = "INVALID"
        Case cAmount > cLimit * 5
            CheckHullCertificate15 = "REFER"
        Case cAmount > cLimit
            CheckHullCertificate15 = "REVIEW"
        Case Else
            CheckHullCertificate15 = "OK"
    End Select
End Function

