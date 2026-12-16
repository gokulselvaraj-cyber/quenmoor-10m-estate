# Emea2Liability Bordereau

Finance reconciles the emea2liability bordereau totals against the ledger at the end of each period.
The emea2liability bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| liability ref | str | 10 |
| effective date | date | 8 |
| country code | code | 2 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| line count | int | 5 |

Owner: Finance team.
