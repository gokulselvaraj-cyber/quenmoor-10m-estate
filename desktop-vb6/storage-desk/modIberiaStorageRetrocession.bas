Attribute VB_Name = "modIberiaStorageRetrocession"
Option Explicit

' Module modIberiaStorageRetrocession - shared helpers for iberia storage retrocession

Private Const MAX_IBERIA_STORAGE_RETRO As Long = 1000
Private m_RetrocessionNo As String
Private m_StorageRef As String
Private m_Priority As String
Private m_LienFlag As String
Private m_SettlementDate As String
Private m_LineCount As String
Private m_CreatedTs As String
Private m_InsuredName As String

Public Function CheckIberiaStorageRetrocession79(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaStorageRetrocession79 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaStorageRetrocession79 = "REFER"
        Case cAmount > cLimit
            CheckIberiaStorageRetrocession79 = "REVIEW"
        Case Else
            CheckIberiaStorageRetrocession79 = "OK"
    End Select
End Function

Public Function FormatStorageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef = ""
        Exit Function
    End If
    FormatStorageRef = Trim$(CStr(v))
End Function

Private Function LoadIberiaStorageRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_STORAGE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaStorageRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadIberiaStorageRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaStorageRetrocession", Err.Number, Err.Description
    LoadIberiaStorageRetrocession = False
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Private Function LoadIberiaStorageRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_STORAGE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaStorageRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadIberiaStorageRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaStorageRetrocession2", Err.Number, Err.Description
    LoadIberiaStorageRetrocession2 = False
End Function

