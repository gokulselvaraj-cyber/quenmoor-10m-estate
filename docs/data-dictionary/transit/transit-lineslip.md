# Transit Lineslip

Finance reconciles the transit lineslip totals against the ledger at the end of each period.
Underwriting authority limits apply to the transit lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| transit ref | str | 12 |
| settlement date | date | 8 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| currency code | code | 3 |
| priority | int | 3 |
| created ts | ts | 26 |

Owner: Finance team.
