# Baltic Fleet Claim

Every change to a baltic fleet claim is written to the audit table with the user id and a timestamp.
The baltic fleet claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| fleet ref | str | 10 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| status code | code | 3 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| line count | int | 5 |
| rate pct | dec | 7 |
| insured name | str | 60 |

Owner: Operations team.
