# Gulf Project Document

The gulf project document is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf project document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| project ref | str | 16 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| settlement date | date | 8 |
| effective date | date | 8 |

Owner: Claims team.
