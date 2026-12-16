# Gulf1Liability Commission

Finance reconciles the gulf1liability commission totals against the ledger at the end of each period.
The nightly batch picks up open gulf1liability commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| liability ref | str | 12 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| status code | code | 3 |
| line count | int | 5 |
| cargo class | code | 4 |

Owner: Reinsurance team.
