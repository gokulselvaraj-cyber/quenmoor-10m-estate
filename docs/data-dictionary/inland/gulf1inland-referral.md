# Gulf1Inland Referral

Every change to a gulf1inland referral is written to the audit table with the user id and a timestamp.
The gulf1inland referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| inland ref | str | 10 |
| remarks | str | 120 |
| contact email | str | 80 |
| country code | code | 2 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| insured name | str | 60 |
| settlement date | date | 8 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
