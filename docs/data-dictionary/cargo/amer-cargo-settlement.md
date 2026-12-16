# Amer Cargo Settlement

Every change to a amer cargo settlement is written to the audit table with the user id and a timestamp.
Finance reconciles the amer cargo settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| cargo ref | str | 16 |
| country code | code | 2 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| created ts | ts | 26 |

Owner: Finance team.
