# Nordic1Offshore Referral

Every change to a nordic1offshore referral is written to the audit table with the user id and a timestamp.
The nordic1offshore referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| offshore ref | str | 12 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| priority | int | 3 |
| currency code | code | 3 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| net amount | dec | 15 |

Owner: Underwriting team.
