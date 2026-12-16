# Gulf Hull Vessel

Finance reconciles the gulf hull vessel totals against the ledger at the end of each period.
The gulf hull vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| hull ref | str | 16 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| created by | str | 12 |
| contact email | str | 80 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| country code | code | 2 |
| effective date | date | 8 |

Owner: Operations team.
