# Levant2Inland Lineslip

Finance reconciles the levant2inland lineslip totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2inland lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| inland ref | str | 10 |
| line count | int | 5 |
| container count | int | 5 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |

Owner: Operations team.
