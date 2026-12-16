# Nordic Reinsurance Warranty

Finance reconciles the nordic reinsurance warranty totals against the ledger at the end of each period.
The nordic reinsurance warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| reinsurance ref | str | 12 |
| port of loading | str | 5 |
| priority | int | 3 |
| insured name | str | 60 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |

Owner: Claims team.
