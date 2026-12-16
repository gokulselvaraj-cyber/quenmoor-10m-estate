# Fleet Endorsement

The fleet endorsement is created when the broker binds cover and is closed once the final settlement is posted.
The fleet endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| fleet ref | str | 10 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| priority | int | 3 |
| tax amount | dec | 13 |
| country code | code | 2 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| status code | code | 3 |

Owner: Underwriting team.
