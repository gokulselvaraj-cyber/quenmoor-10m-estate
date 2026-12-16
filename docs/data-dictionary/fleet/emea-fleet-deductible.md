# Emea Fleet Deductible

The emea fleet deductible is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea fleet deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| fleet ref | str | 16 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| container count | int | 5 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
