# Apac1Offshore Excess

Every change to a apac1offshore excess is written to the audit table with the user id and a timestamp.
The apac1offshore excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| offshore ref | str | 10 |
| status code | code | 3 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| created by | str | 12 |
| vessel name | str | 40 |
| priority | int | 3 |
| rate pct | dec | 7 |

Owner: Operations team.
