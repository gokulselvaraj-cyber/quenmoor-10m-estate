# Levant Marine Referral

Every change to a levant marine referral is written to the audit table with the user id and a timestamp.
The levant marine referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| marine ref | str | 10 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| container count | int | 5 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| port of loading | str | 5 |
| line count | int | 5 |

Owner: Operations team.
