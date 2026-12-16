# Gulf Offshore Coverage

Finance reconciles the gulf offshore coverage totals against the ledger at the end of each period.
The gulf offshore coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| offshore ref | str | 10 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| status code | code | 3 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| created ts | ts | 26 |

Owner: Reinsurance team.
