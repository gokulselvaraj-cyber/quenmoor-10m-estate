# Emea2Hull Commission

Every change to a emea2hull commission is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2hull commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| hull ref | str | 10 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| currency code | code | 3 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| created by | str | 12 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |

Owner: Finance team.
