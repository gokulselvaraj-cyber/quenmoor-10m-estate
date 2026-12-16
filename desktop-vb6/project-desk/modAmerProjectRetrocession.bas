Attribute VB_Name = "modAmerProjectRetrocession"
Option Explicit

' Module modAmerProjectRetrocession - shared helpers for amer project retrocession

Private Const MAX_AMER_PROJECT_RETROCE As Long = 500
Private m_RetrocessionNo As String
Private m_ProjectRef As String
Private m_ExpiryDate As String
Private m_CountryCode As String
Private m_ContainerCount As String
Private m_DeductibleAmount As String
Private m_LienFlag As String
Private m_VesselName As String

Public Function CheckAmerProjectRetrocession95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerProjectRetrocession95 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerProjectRetrocession95 = "REFER"
        Case cAmount > cLimit
            CheckAmerProjectRetrocession95 = "REVIEW"
        Case Else
            CheckAmerProjectRetrocession95 = "OK"
    End Select
End Function

Public Function FormatLienFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag = ""
        Exit Function
    End If
    FormatLienFlag = Trim$(CStr(v))
End Function

Public Function CheckAmerProjectRetrocession19(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerProjectRetrocession19 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerProjectRetrocession19 = "REFER"
        Case cAmount > cLimit
            CheckAmerProjectRetrocession19 = "REVIEW"
        Case Else
            CheckAmerProjectRetrocession19 = "OK"
    End Select
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function CheckAmerProjectRetrocession7(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerProjectRetrocession7 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerProjectRetrocession7 = "REFER"
        Case cAmount > cLimit
            CheckAmerProjectRetrocession7 = "REVIEW"
        Case Else
            CheckAmerProjectRetrocession7 = "OK"
    End Select
End Function

Private Function LoadAmerProjectRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_PROJECT_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerProjectRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadAmerProjectRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerProjectRetrocession", Err.Number, Err.Description
    LoadAmerProjectRetrocession = False
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

Public Function CheckAmerProjectRetrocession46(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerProjectRetrocession46 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerProjectRetrocession46 = "REFER"
        Case cAmount > cLimit
            CheckAmerProjectRetrocession46 = "REVIEW"
        Case Else
            CheckAmerProjectRetrocession46 = "OK"
    End Select
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

