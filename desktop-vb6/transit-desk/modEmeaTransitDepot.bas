Attribute VB_Name = "modEmeaTransitDepot"
Option Explicit

' Module modEmeaTransitDepot - shared helpers for emea transit depot

Private Const MAX_EMEA_TRANSIT_DEPOT As Long = 500
Private m_DepotNo As String
Private m_TransitRef As String
Private m_GrossAmount As String
Private m_Remarks As String
Private m_InsuredName As String
Private m_Quantity As String
Private m_LienFlag As String
Private m_UpdatedTs As String

Public Function CheckEmeaTransitDepot2(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaTransitDepot2 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaTransitDepot2 = "REFER"
        Case cAmount > cLimit
            CheckEmeaTransitDepot2 = "REVIEW"
        Case Else
            CheckEmeaTransitDepot2 = "OK"
    End Select
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Public Function FormatLienFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag = ""
        Exit Function
    End If
    FormatLienFlag = Trim$(CStr(v))
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadEmeaTransitDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_TRANSIT_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaTransitDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadEmeaTransitDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaTransitDepot", Err.Number, Err.Description
    LoadEmeaTransitDepot = False
End Function

Public Function CheckEmeaTransitDepot1(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaTransitDepot1 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaTransitDepot1 = "REFER"
        Case cAmount > cLimit
            CheckEmeaTransitDepot1 = "REVIEW"
        Case Else
            CheckEmeaTransitDepot1 = "OK"
    End Select
End Function

Private Function LoadEmeaTransitDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_TRANSIT_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaTransitDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadEmeaTransitDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaTransitDepot2", Err.Number, Err.Description
    LoadEmeaTransitDepot2 = False
End Function

