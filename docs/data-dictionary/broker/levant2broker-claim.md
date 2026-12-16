# Levant2Broker Claim

Finance reconciles the levant2broker claim totals against the ledger at the end of each period.
Finance reconciles the levant2broker claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| broker ref | str | 10 |
| container count | int | 5 |
| quantity | int | 9 |
| insured name | str | 60 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| approved flag | bool | 1 |

Owner: Finance team.
