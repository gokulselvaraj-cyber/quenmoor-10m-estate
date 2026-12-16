# Nordic1Liability Currency

Finance reconciles the nordic1liability currency totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1liability currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| liability ref | str | 16 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| created by | str | 12 |
| currency code | code | 3 |
| status code | code | 3 |
| remarks | str | 120 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| approved flag | bool | 1 |

Owner: Underwriting team.
