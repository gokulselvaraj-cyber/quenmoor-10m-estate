# Nordic Inland Renewal

The nordic inland renewal is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic inland renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| inland ref | str | 12 |
| quantity | int | 9 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| country code | code | 2 |
| created by | str | 12 |
| priority | int | 3 |
| cancelled flag | bool | 1 |

Owner: Claims team.
