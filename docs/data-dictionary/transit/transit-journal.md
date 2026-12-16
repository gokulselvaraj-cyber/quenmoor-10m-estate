# Transit Journal

The transit journal is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the transit journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| transit ref | str | 10 |
| settlement date | date | 8 |
| insured name | str | 60 |
| remarks | str | 120 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| port of loading | str | 5 |

Owner: Claims team.
