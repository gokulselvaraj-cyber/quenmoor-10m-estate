# Levant Broker Quote

The levant broker quote is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant broker quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| broker ref | str | 16 |
| peril code | code | 4 |
| expiry date | date | 8 |
| priority | int | 3 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| currency code | code | 3 |
| status code | code | 3 |
| cargo class | code | 4 |
| contact email | str | 80 |
| created ts | ts | 26 |
| insured name | str | 60 |

Owner: Reinsurance team.
