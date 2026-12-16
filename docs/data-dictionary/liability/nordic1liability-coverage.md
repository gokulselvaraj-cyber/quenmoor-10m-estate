# Nordic1Liability Coverage

Finance reconciles the nordic1liability coverage totals against the ledger at the end of each period.
Every change to a nordic1liability coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| liability ref | str | 16 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| expiry date | date | 8 |
| priority | int | 3 |
| container count | int | 5 |
| sum insured | dec | 15 |

Owner: Finance team.
