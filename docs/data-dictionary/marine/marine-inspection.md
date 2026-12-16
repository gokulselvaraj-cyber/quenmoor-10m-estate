# Marine Inspection

Finance reconciles the marine inspection totals against the ledger at the end of each period.
The marine inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| marine ref | str | 12 |
| line count | int | 5 |
| priority | int | 3 |
| contact email | str | 80 |
| currency code | code | 3 |
| effective date | date | 8 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| updated ts | ts | 26 |

Owner: Operations team.
