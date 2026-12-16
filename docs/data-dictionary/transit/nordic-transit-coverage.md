# Nordic Transit Coverage

Every change to a nordic transit coverage is written to the audit table with the user id and a timestamp.
The nordic transit coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| transit ref | str | 16 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
