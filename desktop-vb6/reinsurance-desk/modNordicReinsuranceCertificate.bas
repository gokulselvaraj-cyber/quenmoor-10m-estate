Attribute VB_Name = "modNordicReinsuranceCertificate"
Option Explicit

' Module modNordicReinsuranceCertificate - shared helpers for nordic reinsurance certificate

Private Const MAX_NORDIC_REINSURANCE_C As Long = 1000
Private m_CertificateNo As String
Private m_ReinsuranceRef As String
Private m_ExpiryDate As String
Private m_BrokerRef As String
Private m_Remarks As String
Private m_CreatedTs As String
Private m_LineCount As String
Private m_ReserveAmount As String

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function CheckNordicReinsuranceCertificate61(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsuranceCertificate61 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicReinsuranceCertificate61 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsuranceCertificate61 = "REVIEW"
        Case Else
            CheckNordicReinsuranceCertificate61 = "OK"
    End Select
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadNordicReinsuranceCertificate(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_REINSURANCE_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicReinsuranceCertificate = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadNordicReinsuranceCertificate = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicReinsuranceCertificate", Err.Number, Err.Description
    LoadNordicReinsuranceCertificate = False
End Function

Public Function CheckNordicReinsuranceCertificate97(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsuranceCertificate97 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicReinsuranceCertificate97 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsuranceCertificate97 = "REVIEW"
        Case Else
            CheckNordicReinsuranceCertificate97 = "OK"
    End Select
End Function

Public Function FormatReserveAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount2 = ""
        Exit Function
    End If
    FormatReserveAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckNordicReinsuranceCertificate52(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsuranceCertificate52 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicReinsuranceCertificate52 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsuranceCertificate52 = "REVIEW"
        Case Else
            CheckNordicReinsuranceCertificate52 = "OK"
    End Select
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

