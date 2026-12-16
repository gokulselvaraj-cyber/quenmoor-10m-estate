# Levant Transit Slip

Finance reconciles the levant transit slip totals against the ledger at the end of each period.
The levant transit slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| transit ref | str | 16 |
| status code | code | 3 |
| insured name | str | 60 |
| contact email | str | 80 |
| currency code | code | 3 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| cargo class | code | 4 |
| country code | code | 2 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
