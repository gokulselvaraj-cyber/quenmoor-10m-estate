# Nordic1Broker Instalment

Finance reconciles the nordic1broker instalment totals against the ledger at the end of each period.
The nordic1broker instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| broker ref | str | 16 |
| status code | code | 3 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |

Owner: Operations team.
