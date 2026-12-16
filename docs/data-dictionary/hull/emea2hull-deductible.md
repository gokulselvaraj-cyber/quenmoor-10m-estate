# Emea2Hull Deductible

Every change to a emea2hull deductible is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2hull deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| hull ref | str | 10 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| country code | code | 2 |

Owner: Reinsurance team.
