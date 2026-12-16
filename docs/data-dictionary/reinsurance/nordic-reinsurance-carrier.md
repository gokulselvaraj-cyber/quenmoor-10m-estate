# Nordic Reinsurance Carrier

Finance reconciles the nordic reinsurance carrier totals against the ledger at the end of each period.
The nordic reinsurance carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| reinsurance ref | str | 10 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| cargo class | code | 4 |
| priority | int | 3 |

Owner: Operations team.
