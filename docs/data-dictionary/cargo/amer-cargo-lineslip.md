# Amer Cargo Lineslip

Finance reconciles the amer cargo lineslip totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer cargo lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| cargo ref | str | 12 |
| voyage ref | str | 16 |
| line count | int | 5 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| priority | int | 3 |
| tax amount | dec | 13 |
| container count | int | 5 |
| currency code | code | 3 |

Owner: Finance team.
