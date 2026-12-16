Attribute VB_Name = "modLiabilityRetrocession"
Option Explicit

' Module modLiabilityRetrocession - shared helpers for liability retrocession

Private Const MAX_LIABILITY_RETROCESSI As Long = 1000
Private m_RetrocessionNo As String
Private m_LiabilityRef As String
Private m_ContainerCount As String
Private m_SumInsured As String
Private m_InsuredName As String
Private m_GrossAmount As String
Private m_CargoClass As String
Private m_Quantity As String

Public Function FormatLiabilityRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLiabilityRef = ""
        Exit Function
    End If
    FormatLiabilityRef = Trim$(CStr(v))
End Function

Public Function CheckLiabilityRetrocession61(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckLiabilityRetrocession61 = "INVALID"
        Case cAmount > cLimit * 2
            CheckLiabilityRetrocession61 = "REFER"
        Case cAmount > cLimit
            CheckLiabilityRetrocession61 = "REVIEW"
        Case Else
            CheckLiabilityRetrocession61 = "OK"
    End Select
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Private Function LoadLiabilityRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM LIABILITY_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadLiabilityRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadLiabilityRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadLiabilityRetrocession", Err.Number, Err.Description
    LoadLiabilityRetrocession = False
End Function

Private Function LoadLiabilityRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM LIABILITY_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadLiabilityRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadLiabilityRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadLiabilityRetrocession2", Err.Number, Err.Description
    LoadLiabilityRetrocession2 = False
End Function

Public Function CheckLiabilityRetrocession36(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckLiabilityRetrocession36 = "INVALID"
        Case cAmount > cLimit * 2
            CheckLiabilityRetrocession36 = "REFER"
        Case cAmount > cLimit
            CheckLiabilityRetrocession36 = "REVIEW"
        Case Else
            CheckLiabilityRetrocession36 = "OK"
    End Select
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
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

Public Function FormatCurrencyCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode = ""
        Exit Function
    End If
    FormatCurrencyCode = Trim$(CStr(v))
End Function

Public Function CheckLiabilityRetrocession93(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckLiabilityRetrocession93 = "INVALID"
        Case cAmount > cLimit * 5
            CheckLiabilityRetrocession93 = "REFER"
        Case cAmount > cLimit
            CheckLiabilityRetrocession93 = "REVIEW"
        Case Else
            CheckLiabilityRetrocession93 = "OK"
    End Select
End Function

Private Function LoadLiabilityRetrocession3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM LIABILITY_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadLiabilityRetrocession3 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadLiabilityRetrocession3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadLiabilityRetrocession3", Err.Number, Err.Description
    LoadLiabilityRetrocession3 = False
End Function

Private Function LoadLiabilityRetrocession4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM LIABILITY_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadLiabilityRetrocession4 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadLiabilityRetrocession4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadLiabilityRetrocession4", Err.Number, Err.Description
    LoadLiabilityRetrocession4 = False
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckLiabilityRetrocession84(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckLiabilityRetrocession84 = "INVALID"
        Case cAmount > cLimit * 5
            CheckLiabilityRetrocession84 = "REFER"
        Case cAmount > cLimit
            CheckLiabilityRetrocession84 = "REVIEW"
        Case Else
            CheckLiabilityRetrocession84 = "OK"
    End Select
End Function

