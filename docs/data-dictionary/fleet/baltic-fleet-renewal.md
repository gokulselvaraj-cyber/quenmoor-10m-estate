# Baltic Fleet Renewal

Finance reconciles the baltic fleet renewal totals against the ledger at the end of each period.
The baltic fleet renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| fleet ref | str | 16 |
| contact email | str | 80 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| tax amount | dec | 13 |
| line count | int | 5 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| country code | code | 2 |

Owner: Underwriting team.
