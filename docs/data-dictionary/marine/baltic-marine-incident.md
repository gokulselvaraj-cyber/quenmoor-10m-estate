# Baltic Marine Incident

The baltic marine incident is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic marine incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| marine ref | str | 16 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| settlement date | date | 8 |
| line count | int | 5 |
| priority | int | 3 |

Owner: Finance team.
