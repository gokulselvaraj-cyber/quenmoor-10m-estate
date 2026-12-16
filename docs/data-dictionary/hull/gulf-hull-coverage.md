# Gulf Hull Coverage

Underwriting authority limits apply to the gulf hull coverage; amounts above the limit go to a referral queue.
Finance reconciles the gulf hull coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| hull ref | str | 12 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| remarks | str | 120 |
| reserve amount | dec | 15 |

Owner: Finance team.
