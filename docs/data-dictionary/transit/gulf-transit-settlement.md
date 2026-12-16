# Gulf Transit Settlement

Finance reconciles the gulf transit settlement totals against the ledger at the end of each period.
The gulf transit settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| transit ref | str | 12 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| status code | code | 3 |
| peril code | code | 4 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| priority | int | 3 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| container count | int | 5 |

Owner: Reinsurance team.
