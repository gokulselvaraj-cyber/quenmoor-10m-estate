# Apac1Project Slip

Finance reconciles the apac1project slip totals against the ledger at the end of each period.
Every change to a apac1project slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| project ref | str | 16 |
| expiry date | date | 8 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| insured name | str | 60 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
