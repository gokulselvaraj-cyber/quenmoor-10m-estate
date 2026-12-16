# Project Recovery

Finance reconciles the project recovery totals against the ledger at the end of each period.
The project recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| project ref | str | 12 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| container count | int | 5 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| effective date | date | 8 |
| net amount | dec | 15 |

Owner: Reinsurance team.
