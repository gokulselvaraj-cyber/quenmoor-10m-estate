# Baltic1Hull Audit

The baltic1hull audit is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1hull audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| hull ref | str | 10 |
| updated ts | ts | 26 |
| country code | code | 2 |
| created by | str | 12 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| status code | code | 3 |
| deductible amount | dec | 15 |

Owner: Claims team.
