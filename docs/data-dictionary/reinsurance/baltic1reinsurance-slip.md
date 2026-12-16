# Baltic1Reinsurance Slip

Finance reconciles the baltic1reinsurance slip totals against the ledger at the end of each period.
The baltic1reinsurance slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| reinsurance ref | str | 10 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| created ts | ts | 26 |
| contact email | str | 80 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
