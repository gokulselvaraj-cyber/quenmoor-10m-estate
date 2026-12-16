Attribute VB_Name = "modTransitRetrocession"
Option Explicit

' Module modTransitRetrocession - shared helpers for transit retrocession

Private Const MAX_TRANSIT_RETROCESSION As Long = 20000
Private m_RetrocessionNo As String
Private m_TransitRef As String
Private m_SurveyorRef As String
Private m_ExpiryDate As String
Private m_GrossAmount As String
Private m_NetAmount As String
Private m_EffectiveDate As String
Private m_SumInsured As String

Public Function FormatTransitRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTransitRef = ""
        Exit Function
    End If
    FormatTransitRef = Trim$(CStr(v))
End Function

Public Function CheckTransitRetrocession22(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckTransitRetrocession22 = "INVALID"
        Case cAmount > cLimit * 3
            CheckTransitRetrocession22 = "REFER"
        Case cAmount > cLimit
            CheckTransitRetrocession22 = "REVIEW"
        Case Else
            CheckTransitRetrocession22 = "OK"
    End Select
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckTransitRetrocession20(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckTransitRetrocession20 = "INVALID"
        Case cAmount > cLimit * 2
            CheckTransitRetrocession20 = "REFER"
        Case cAmount > cLimit
            CheckTransitRetrocession20 = "REVIEW"
        Case Else
            CheckTransitRetrocession20 = "OK"
    End Select
End Function

Private Function LoadTransitRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM TRANSIT_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadTransitRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadTransitRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadTransitRetrocession", Err.Number, Err.Description
    LoadTransitRetrocession = False
End Function

