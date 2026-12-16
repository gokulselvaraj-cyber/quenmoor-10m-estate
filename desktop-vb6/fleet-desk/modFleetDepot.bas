Attribute VB_Name = "modFleetDepot"
Option Explicit

' Module modFleetDepot - shared helpers for fleet depot

Private Const MAX_FLEET_DEPOT As Long = 5000
Private m_DepotNo As String
Private m_FleetRef As String
Private m_InsuredName As String
Private m_TaxAmount As String
Private m_Remarks As String
Private m_SurveyorRef As String
Private m_LienFlag As String
Private m_PortOfLoading As String

Public Function CheckFleetDepot36(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckFleetDepot36 = "INVALID"
        Case cAmount > cLimit * 2
            CheckFleetDepot36 = "REFER"
        Case cAmount > cLimit
            CheckFleetDepot36 = "REVIEW"
        Case Else
            CheckFleetDepot36 = "OK"
    End Select
End Function

Public Function FormatLienFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag = ""
        Exit Function
    End If
    FormatLienFlag = Trim$(CStr(v))
End Function

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadFleetDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM FLEET_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadFleetDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadFleetDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadFleetDepot", Err.Number, Err.Description
    LoadFleetDepot = False
End Function

Public Function CheckFleetDepot26(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckFleetDepot26 = "INVALID"
        Case cAmount > cLimit * 2
            CheckFleetDepot26 = "REFER"
        Case cAmount > cLimit
            CheckFleetDepot26 = "REVIEW"
        Case Else
            CheckFleetDepot26 = "OK"
    End Select
End Function

Public Function FormatExpiryDate2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate2 = ""
        Exit Function
    End If
    FormatExpiryDate2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatFleetRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatFleetRef = ""
        Exit Function
    End If
    FormatFleetRef = Trim$(CStr(v))
End Function

Private Function LoadFleetDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM FLEET_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadFleetDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadFleetDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadFleetDepot2", Err.Number, Err.Description
    LoadFleetDepot2 = False
End Function

Private Function LoadFleetDepot3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM FLEET_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadFleetDepot3 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadFleetDepot3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadFleetDepot3", Err.Number, Err.Description
    LoadFleetDepot3 = False
End Function

Public Function CheckFleetDepot33(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckFleetDepot33 = "INVALID"
        Case cAmount > cLimit * 5
            CheckFleetDepot33 = "REFER"
        Case cAmount > cLimit
            CheckFleetDepot33 = "REVIEW"
        Case Else
            CheckFleetDepot33 = "OK"
    End Select
End Function

