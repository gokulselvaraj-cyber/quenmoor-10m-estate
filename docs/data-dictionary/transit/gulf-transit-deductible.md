# Gulf Transit Deductible

The gulf transit deductible is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf transit deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| transit ref | str | 10 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| peril code | code | 4 |
| status code | code | 3 |
| broker ref | str | 14 |
| line count | int | 5 |
| contact email | str | 80 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
