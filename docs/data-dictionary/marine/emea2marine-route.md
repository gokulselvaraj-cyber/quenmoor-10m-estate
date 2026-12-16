# Emea2Marine Route

Finance reconciles the emea2marine route totals against the ledger at the end of each period.
Every change to a emea2marine route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| marine ref | str | 10 |
| treaty ref | str | 12 |
| line count | int | 5 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| currency code | code | 3 |

Owner: Finance team.
