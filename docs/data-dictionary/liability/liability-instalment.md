# Liability Instalment

Finance reconciles the liability instalment totals against the ledger at the end of each period.
The liability instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| liability ref | str | 10 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| remarks | str | 120 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| port of discharge | str | 5 |

Owner: Claims team.
