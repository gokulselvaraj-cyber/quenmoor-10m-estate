# Gulf Hull Audit

Finance reconciles the gulf hull audit totals against the ledger at the end of each period.
The gulf hull audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| hull ref | str | 10 |
| rate pct | dec | 7 |
| created by | str | 12 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| cargo class | code | 4 |

Owner: Underwriting team.
