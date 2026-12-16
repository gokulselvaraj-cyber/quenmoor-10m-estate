# Transit Clause

The transit clause is created when the broker binds cover and is closed once the final settlement is posted.
The transit clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| transit ref | str | 16 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| priority | int | 3 |
| expiry date | date | 8 |
| port of loading | str | 5 |

Owner: Claims team.
