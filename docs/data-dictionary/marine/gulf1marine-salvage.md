# Gulf1Marine Salvage

The gulf1marine salvage is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1marine salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| marine ref | str | 16 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
