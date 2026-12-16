Attribute VB_Name = "modEmeaInlandDepot"
Option Explicit

' Module modEmeaInlandDepot - shared helpers for emea inland depot

Private Const MAX_EMEA_INLAND_DEPOT As Long = 1000
Private m_DepotNo As String
Private m_InlandRef As String
Private m_VesselName As String
Private m_ApprovedFlag As String
Private m_CreatedBy As String
Private m_PerilCode As String
Private m_InsuredName As String
Private m_CountryCode As String

Public Function CheckEmeaInlandDepot22(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaInlandDepot22 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaInlandDepot22 = "REFER"
        Case cAmount > cLimit
            CheckEmeaInlandDepot22 = "REVIEW"
        Case Else
            CheckEmeaInlandDepot22 = "OK"
    End Select
End Function

Public Function CheckEmeaInlandDepot94(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaInlandDepot94 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaInlandDepot94 = "REFER"
        Case cAmount > cLimit
            CheckEmeaInlandDepot94 = "REVIEW"
        Case Else
            CheckEmeaInlandDepot94 = "OK"
    End Select
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckEmeaInlandDepot37(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaInlandDepot37 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaInlandDepot37 = "REFER"
        Case cAmount > cLimit
            CheckEmeaInlandDepot37 = "REVIEW"
        Case Else
            CheckEmeaInlandDepot37 = "OK"
    End Select
End Function

Public Function CheckEmeaInlandDepot77(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaInlandDepot77 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaInlandDepot77 = "REFER"
        Case cAmount > cLimit
            CheckEmeaInlandDepot77 = "REVIEW"
        Case Else
            CheckEmeaInlandDepot77 = "OK"
    End Select
End Function

Private Function LoadEmeaInlandDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_INLAND_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaInlandDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadEmeaInlandDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaInlandDepot", Err.Number, Err.Description
    LoadEmeaInlandDepot = False
End Function

