# Hull Exclusion

Finance reconciles the hull exclusion totals against the ledger at the end of each period.
The hull exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| hull ref | str | 10 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| country code | code | 2 |

Owner: Claims team.
