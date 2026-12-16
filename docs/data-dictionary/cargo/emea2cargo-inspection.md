# Emea2Cargo Inspection

Every change to a emea2cargo inspection is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2cargo inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| cargo ref | str | 10 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| container count | int | 5 |
| status code | code | 3 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Finance team.
