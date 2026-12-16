# Amer Liability Settlement

Finance reconciles the amer liability settlement totals against the ledger at the end of each period.
Every change to a amer liability settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| liability ref | str | 12 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| container count | int | 5 |
| created by | str | 12 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Claims team.
