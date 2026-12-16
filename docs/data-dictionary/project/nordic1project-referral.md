# Nordic1Project Referral

The nordic1project referral is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1project referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| project ref | str | 10 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| peril code | code | 4 |
| status code | code | 3 |

Owner: Claims team.
