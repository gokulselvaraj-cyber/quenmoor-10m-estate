# Baltic1Offshore Port

Finance reconciles the baltic1offshore port totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1offshore port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| offshore ref | str | 10 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| created by | str | 12 |

Owner: Finance team.
