# Nordic Fleet Claim

The nordic fleet claim is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic fleet claim; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| fleet ref | str | 10 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| insured name | str | 60 |
| currency code | code | 3 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| contact email | str | 80 |

Owner: Reinsurance team.
