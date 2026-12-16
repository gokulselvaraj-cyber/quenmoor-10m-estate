# Iberia Project Surveyor

The iberia project surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia project surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| project ref | str | 16 |
| country code | code | 2 |
| line count | int | 5 |
| status code | code | 3 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
