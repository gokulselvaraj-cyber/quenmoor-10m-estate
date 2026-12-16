# Inland Cession

Finance reconciles the inland cession totals against the ledger at the end of each period.
Every change to a inland cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| inland ref | str | 10 |
| port of discharge | str | 5 |
| status code | code | 3 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| updated ts | ts | 26 |

Owner: Finance team.
