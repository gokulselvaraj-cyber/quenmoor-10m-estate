# Levant Marine Policy

Underwriting authority limits apply to the levant marine policy; amounts above the limit go to a referral queue.
The levant marine policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| marine ref | str | 10 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| effective date | date | 8 |
| insured name | str | 60 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| quantity | int | 9 |

Owner: Finance team.
