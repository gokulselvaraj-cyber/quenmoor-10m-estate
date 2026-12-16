Attribute VB_Name = "modFleetRetrocession"
Option Explicit

' Module modFleetRetrocession - shared helpers for fleet retrocession

Private Const MAX_FLEET_RETROCESSION As Long = 5000
Private m_RetrocessionNo As String
Private m_FleetRef As String
Private m_CountryCode As String
Private m_EffectiveDate As String
Private m_DeductibleAmount As String
Private m_InsuredName As String
Private m_SurveyorRef As String
Private m_Quantity As String

Public Function CheckFleetRetrocession58(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckFleetRetrocession58 = "INVALID"
        Case cAmount > cLimit * 3
            CheckFleetRetrocession58 = "REFER"
        Case cAmount > cLimit
            CheckFleetRetrocession58 = "REVIEW"
        Case Else
            CheckFleetRetrocession58 = "OK"
    End Select
End Function

Public Function CheckFleetRetrocession30(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckFleetRetrocession30 = "INVALID"
        Case cAmount > cLimit * 2
            CheckFleetRetrocession30 = "REFER"
        Case cAmount > cLimit
            CheckFleetRetrocession30 = "REVIEW"
        Case Else
            CheckFleetRetrocession30 = "OK"
    End Select
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatFleetRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatFleetRef = ""
        Exit Function
    End If
    FormatFleetRef = Trim$(CStr(v))
End Function

Public Function FormatRetrocessionNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRetrocessionNo = ""
        Exit Function
    End If
    FormatRetrocessionNo = Trim$(CStr(v))
End Function

Private Function LoadFleetRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM FLEET_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadFleetRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadFleetRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadFleetRetrocession", Err.Number, Err.Description
    LoadFleetRetrocession = False
End Function

Public Function CheckFleetRetrocession59(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckFleetRetrocession59 = "INVALID"
        Case cAmount > cLimit * 2
            CheckFleetRetrocession59 = "REFER"
        Case cAmount > cLimit
            CheckFleetRetrocession59 = "REVIEW"
        Case Else
            CheckFleetRetrocession59 = "OK"
    End Select
End Function

Public Function FormatEffectiveDate2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate2 = ""
        Exit Function
    End If
    FormatEffectiveDate2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Private Function LoadFleetRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM FLEET_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadFleetRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadFleetRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadFleetRetrocession2", Err.Number, Err.Description
    LoadFleetRetrocession2 = False
End Function

Private Function LoadFleetRetrocession3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM FLEET_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadFleetRetrocession3 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadFleetRetrocession3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadFleetRetrocession3", Err.Number, Err.Description
    LoadFleetRetrocession3 = False
End Function

