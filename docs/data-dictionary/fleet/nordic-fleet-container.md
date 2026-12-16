# Nordic Fleet Container

Underwriting authority limits apply to the nordic fleet container; amounts above the limit go to a referral queue.
The nordic fleet container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| fleet ref | str | 12 |
| vessel name | str | 40 |
| quantity | int | 9 |
| cargo class | code | 4 |
| status code | code | 3 |
| line count | int | 5 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| voyage ref | str | 16 |

Owner: Finance team.
