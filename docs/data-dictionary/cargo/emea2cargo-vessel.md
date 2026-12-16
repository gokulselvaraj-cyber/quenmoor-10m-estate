# Emea2Cargo Vessel

Finance reconciles the emea2cargo vessel totals against the ledger at the end of each period.
The emea2cargo vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| cargo ref | str | 12 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| country code | code | 2 |
| created by | str | 12 |
| line count | int | 5 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
