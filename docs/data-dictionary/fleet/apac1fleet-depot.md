# Apac1Fleet Depot

Every change to a apac1fleet depot is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1fleet depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| fleet ref | str | 12 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| created ts | ts | 26 |
| container count | int | 5 |

Owner: Underwriting team.
