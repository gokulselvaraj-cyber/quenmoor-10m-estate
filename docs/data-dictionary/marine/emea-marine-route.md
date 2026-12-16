# Emea Marine Route

Underwriting authority limits apply to the emea marine route; amounts above the limit go to a referral queue.
The emea marine route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| marine ref | str | 16 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| created by | str | 12 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| created ts | ts | 26 |

Owner: Claims team.
