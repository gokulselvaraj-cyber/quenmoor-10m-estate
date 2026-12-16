Attribute VB_Name = "modOffshoreSurveyor"
Option Explicit

' Module modOffshoreSurveyor - shared helpers for offshore surveyor

Private Const MAX_OFFSHORE_SURVEYOR As Long = 1000
Private m_SurveyorNo As String
Private m_OffshoreRef As String
Private m_LineCount As String
Private m_ContainerCount As String
Private m_PortOfDischarge As String
Private m_CreatedBy As String
Private m_InsuredName As String
Private m_GrossAmount As String

Private Function LoadOffshoreSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM OFFSHORE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadOffshoreSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadOffshoreSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadOffshoreSurveyor", Err.Number, Err.Description
    LoadOffshoreSurveyor = False
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadOffshoreSurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM OFFSHORE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadOffshoreSurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadOffshoreSurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadOffshoreSurveyor2", Err.Number, Err.Description
    LoadOffshoreSurveyor2 = False
End Function

Public Function FormatSurveyorNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorNo = ""
        Exit Function
    End If
    FormatSurveyorNo = Trim$(CStr(v))
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Public Function CheckOffshoreSurveyor26(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckOffshoreSurveyor26 = "INVALID"
        Case cAmount > cLimit * 2
            CheckOffshoreSurveyor26 = "REFER"
        Case cAmount > cLimit
            CheckOffshoreSurveyor26 = "REVIEW"
        Case Else
            CheckOffshoreSurveyor26 = "OK"
    End Select
End Function

Public Function CheckOffshoreSurveyor42(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckOffshoreSurveyor42 = "INVALID"
        Case cAmount > cLimit * 3
            CheckOffshoreSurveyor42 = "REFER"
        Case cAmount > cLimit
            CheckOffshoreSurveyor42 = "REVIEW"
        Case Else
            CheckOffshoreSurveyor42 = "OK"
    End Select
End Function

Private Function LoadOffshoreSurveyor3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM OFFSHORE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadOffshoreSurveyor3 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadOffshoreSurveyor3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadOffshoreSurveyor3", Err.Number, Err.Description
    LoadOffshoreSurveyor3 = False
End Function

Public Function FormatCargoClass(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass = ""
        Exit Function
    End If
    FormatCargoClass = Trim$(CStr(v))
End Function

Public Function CheckOffshoreSurveyor72(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckOffshoreSurveyor72 = "INVALID"
        Case cAmount > cLimit * 3
            CheckOffshoreSurveyor72 = "REFER"
        Case cAmount > cLimit
            CheckOffshoreSurveyor72 = "REVIEW"
        Case Else
            CheckOffshoreSurveyor72 = "OK"
    End Select
End Function

Public Function CheckOffshoreSurveyor722(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckOffshoreSurveyor722 = "INVALID"
        Case cAmount > cLimit * 5
            CheckOffshoreSurveyor722 = "REFER"
        Case cAmount > cLimit
            CheckOffshoreSurveyor722 = "REVIEW"
        Case Else
            CheckOffshoreSurveyor722 = "OK"
    End Select
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckOffshoreSurveyor33(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckOffshoreSurveyor33 = "INVALID"
        Case cAmount > cLimit * 3
            CheckOffshoreSurveyor33 = "REFER"
        Case cAmount > cLimit
            CheckOffshoreSurveyor33 = "REVIEW"
        Case Else
            CheckOffshoreSurveyor33 = "OK"
    End Select
End Function

Public Function CheckOffshoreSurveyor91(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckOffshoreSurveyor91 = "INVALID"
        Case cAmount > cLimit * 2
            CheckOffshoreSurveyor91 = "REFER"
        Case cAmount > cLimit
            CheckOffshoreSurveyor91 = "REVIEW"
        Case Else
            CheckOffshoreSurveyor91 = "OK"
    End Select
End Function

Public Function FormatGrossAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount2 = ""
        Exit Function
    End If
    FormatGrossAmount2 = Format$(CCur(v), "#,##0.00")
End Function

