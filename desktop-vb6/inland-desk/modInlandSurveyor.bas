Attribute VB_Name = "modInlandSurveyor"
Option Explicit

' Module modInlandSurveyor - shared helpers for inland surveyor

Private Const MAX_INLAND_SURVEYOR As Long = 500
Private m_SurveyorNo As String
Private m_InlandRef As String
Private m_LienFlag As String
Private m_Quantity As String
Private m_InsuredName As String
Private m_BrokerRef As String
Private m_Remarks As String
Private m_TreatyRef As String

Private Function LoadInlandSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM INLAND_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadInlandSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadInlandSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadInlandSurveyor", Err.Number, Err.Description
    LoadInlandSurveyor = False
End Function

Private Function LoadInlandSurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM INLAND_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadInlandSurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadInlandSurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadInlandSurveyor2", Err.Number, Err.Description
    LoadInlandSurveyor2 = False
End Function

Public Function CheckInlandSurveyor34(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckInlandSurveyor34 = "INVALID"
        Case cAmount > cLimit * 5
            CheckInlandSurveyor34 = "REFER"
        Case cAmount > cLimit
            CheckInlandSurveyor34 = "REVIEW"
        Case Else
            CheckInlandSurveyor34 = "OK"
    End Select
End Function

Private Function LoadInlandSurveyor3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM INLAND_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadInlandSurveyor3 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadInlandSurveyor3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadInlandSurveyor3", Err.Number, Err.Description
    LoadInlandSurveyor3 = False
End Function

Private Function LoadInlandSurveyor4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM INLAND_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadInlandSurveyor4 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadInlandSurveyor4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadInlandSurveyor4", Err.Number, Err.Description
    LoadInlandSurveyor4 = False
End Function

Public Function CheckInlandSurveyor80(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckInlandSurveyor80 = "INVALID"
        Case cAmount > cLimit * 3
            CheckInlandSurveyor80 = "REFER"
        Case cAmount > cLimit
            CheckInlandSurveyor80 = "REVIEW"
        Case Else
            CheckInlandSurveyor80 = "OK"
    End Select
End Function

Public Function CheckInlandSurveyor7(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckInlandSurveyor7 = "INVALID"
        Case cAmount > cLimit * 5
            CheckInlandSurveyor7 = "REFER"
        Case cAmount > cLimit
            CheckInlandSurveyor7 = "REVIEW"
        Case Else
            CheckInlandSurveyor7 = "OK"
    End Select
End Function

Public Function CheckInlandSurveyor98(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckInlandSurveyor98 = "INVALID"
        Case cAmount > cLimit * 5
            CheckInlandSurveyor98 = "REFER"
        Case cAmount > cLimit
            CheckInlandSurveyor98 = "REVIEW"
        Case Else
            CheckInlandSurveyor98 = "OK"
    End Select
End Function

Public Function CheckInlandSurveyor67(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckInlandSurveyor67 = "INVALID"
        Case cAmount > cLimit * 5
            CheckInlandSurveyor67 = "REFER"
        Case cAmount > cLimit
            CheckInlandSurveyor67 = "REVIEW"
        Case Else
            CheckInlandSurveyor67 = "OK"
    End Select
End Function

Public Function FormatCancelledFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag = ""
        Exit Function
    End If
    FormatCancelledFlag = Trim$(CStr(v))
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Private Function LoadInlandSurveyor5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM INLAND_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadInlandSurveyor5 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadInlandSurveyor5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadInlandSurveyor5", Err.Number, Err.Description
    LoadInlandSurveyor5 = False
End Function

