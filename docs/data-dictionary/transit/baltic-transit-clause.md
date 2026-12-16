# Baltic Transit Clause

The baltic transit clause is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic transit clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| transit ref | str | 12 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| insured name | str | 60 |
| currency code | code | 3 |
| quantity | int | 9 |
| contact email | str | 80 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| cargo class | code | 4 |
| priority | int | 3 |

Owner: Underwriting team.
