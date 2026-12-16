# Baltic1Inland Endorsement

The baltic1inland endorsement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1inland endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| inland ref | str | 16 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| line count | int | 5 |
| port of discharge | str | 5 |
| priority | int | 3 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| settlement date | date | 8 |
| insured name | str | 60 |

Owner: Operations team.
