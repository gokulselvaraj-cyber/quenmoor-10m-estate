# Nordic1Hull Salvage

Finance reconciles the nordic1hull salvage totals against the ledger at the end of each period.
Every change to a nordic1hull salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| hull ref | str | 16 |
| sum insured | dec | 15 |
| country code | code | 2 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| expiry date | date | 8 |
| currency code | code | 3 |
| priority | int | 3 |
| rate pct | dec | 7 |

Owner: Finance team.
