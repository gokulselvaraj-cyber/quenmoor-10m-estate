# Nordic Project Surveyor

Underwriting authority limits apply to the nordic project surveyor; amounts above the limit go to a referral queue.
The nordic project surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| project ref | str | 16 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| net amount | dec | 15 |
| status code | code | 3 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| broker ref | str | 14 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |

Owner: Reinsurance team.
