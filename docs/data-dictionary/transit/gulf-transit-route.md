# Gulf Transit Route

Underwriting authority limits apply to the gulf transit route; amounts above the limit go to a referral queue.
The gulf transit route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| transit ref | str | 16 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| status code | code | 3 |
| effective date | date | 8 |
| vessel name | str | 40 |
| line count | int | 5 |
| country code | code | 2 |

Owner: Claims team.
