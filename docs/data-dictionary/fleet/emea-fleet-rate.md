# Emea Fleet Rate

Every change to a emea fleet rate is written to the audit table with the user id and a timestamp.
The emea fleet rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| fleet ref | str | 16 |
| rate pct | dec | 7 |
| status code | code | 3 |
| port of loading | str | 5 |
| country code | code | 2 |
| expiry date | date | 8 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| priority | int | 3 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| quantity | int | 9 |

Owner: Operations team.
