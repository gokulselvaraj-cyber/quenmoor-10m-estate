Attribute VB_Name = "modNordicInlandRetrocession"
Option Explicit

' Module modNordicInlandRetrocession - shared helpers for nordic inland retrocession

Private Const MAX_NORDIC_INLAND_RETROC As Long = 1000
Private m_RetrocessionNo As String
Private m_InlandRef As String
Private m_LienFlag As String
Private m_GrossAmount As String
Private m_GrossWeightKg As String
Private m_SurveyorRef As String
Private m_Priority As String
Private m_TreatyRef As String

Public Function FormatRetrocessionNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRetrocessionNo = ""
        Exit Function
    End If
    FormatRetrocessionNo = Trim$(CStr(v))
End Function

Private Function LoadNordicInlandRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadNordicInlandRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandRetrocession", Err.Number, Err.Description
    LoadNordicInlandRetrocession = False
End Function

Public Function CheckNordicInlandRetrocession14(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandRetrocession14 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicInlandRetrocession14 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandRetrocession14 = "REVIEW"
        Case Else
            CheckNordicInlandRetrocession14 = "OK"
    End Select
End Function

Public Function CheckNordicInlandRetrocession71(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandRetrocession71 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicInlandRetrocession71 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandRetrocession71 = "REVIEW"
        Case Else
            CheckNordicInlandRetrocession71 = "OK"
    End Select
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function CheckNordicInlandRetrocession85(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandRetrocession85 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicInlandRetrocession85 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandRetrocession85 = "REVIEW"
        Case Else
            CheckNordicInlandRetrocession85 = "OK"
    End Select
End Function

Private Function LoadNordicInlandRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadNordicInlandRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandRetrocession2", Err.Number, Err.Description
    LoadNordicInlandRetrocession2 = False
End Function

Public Function CheckNordicInlandRetrocession26(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandRetrocession26 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicInlandRetrocession26 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandRetrocession26 = "REVIEW"
        Case Else
            CheckNordicInlandRetrocession26 = "OK"
    End Select
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Public Function FormatTreatyRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef2 = ""
        Exit Function
    End If
    FormatTreatyRef2 = Trim$(CStr(v))
End Function

Private Function LoadNordicInlandRetrocession3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandRetrocession3 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadNordicInlandRetrocession3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandRetrocession3", Err.Number, Err.Description
    LoadNordicInlandRetrocession3 = False
End Function

