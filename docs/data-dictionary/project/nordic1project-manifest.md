# Nordic1Project Manifest

The nordic1project manifest is created when the broker binds cover and is closed once the final settlement is posted.
The nordic1project manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| project ref | str | 10 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| status code | code | 3 |
| rate pct | dec | 7 |
| created ts | ts | 26 |

Owner: Claims team.
