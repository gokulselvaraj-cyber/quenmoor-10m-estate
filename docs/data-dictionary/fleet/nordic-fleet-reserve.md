# Nordic Fleet Reserve

Finance reconciles the nordic fleet reserve totals against the ledger at the end of each period.
The nordic fleet reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| fleet ref | str | 12 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| status code | code | 3 |
| port of loading | str | 5 |

Owner: Reinsurance team.
