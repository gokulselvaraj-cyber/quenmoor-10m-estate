# Gulf Project Settlement

The gulf project settlement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf project settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| project ref | str | 16 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| status code | code | 3 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| quantity | int | 9 |
| created ts | ts | 26 |

Owner: Reinsurance team.
