# Gulf1Liability Container

The gulf1liability container is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1liability container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| liability ref | str | 10 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| status code | code | 3 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| priority | int | 3 |

Owner: Underwriting team.
