Attribute VB_Name = "modIberiaFleetDepot"
Option Explicit

' Module modIberiaFleetDepot - shared helpers for iberia fleet depot

Private Const MAX_IBERIA_FLEET_DEPOT As Long = 500
Private m_DepotNo As String
Private m_FleetRef As String
Private m_UpdatedTs As String
Private m_LineCount As String
Private m_Quantity As String
Private m_StatusCode As String
Private m_VoyageRef As String
Private m_BrokerRef As String

Public Function CheckIberiaFleetDepot69(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaFleetDepot69 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaFleetDepot69 = "REFER"
        Case cAmount > cLimit
            CheckIberiaFleetDepot69 = "REVIEW"
        Case Else
            CheckIberiaFleetDepot69 = "OK"
    End Select
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatSettlementDate2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate2 = ""
        Exit Function
    End If
    FormatSettlementDate2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function CheckIberiaFleetDepot80(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaFleetDepot80 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaFleetDepot80 = "REFER"
        Case cAmount > cLimit
            CheckIberiaFleetDepot80 = "REVIEW"
        Case Else
            CheckIberiaFleetDepot80 = "OK"
    End Select
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Public Function FormatFleetRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatFleetRef = ""
        Exit Function
    End If
    FormatFleetRef = Trim$(CStr(v))
End Function

Private Function LoadIberiaFleetDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_FLEET_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaFleetDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadIberiaFleetDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaFleetDepot", Err.Number, Err.Description
    LoadIberiaFleetDepot = False
End Function

Public Function FormatSettlementDate3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate3 = ""
        Exit Function
    End If
    FormatSettlementDate3 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatLineCount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount2 = ""
        Exit Function
    End If
    FormatLineCount2 = Trim$(CStr(v))
End Function

Public Function FormatSettlementDate4(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate4 = ""
        Exit Function
    End If
    FormatSettlementDate4 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function FormatSettlementDate5(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate5 = ""
        Exit Function
    End If
    FormatSettlementDate5 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckIberiaFleetDepot802(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaFleetDepot802 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaFleetDepot802 = "REFER"
        Case cAmount > cLimit
            CheckIberiaFleetDepot802 = "REVIEW"
        Case Else
            CheckIberiaFleetDepot802 = "OK"
    End Select
End Function

