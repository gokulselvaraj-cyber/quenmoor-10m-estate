# Gulf1Storage Cession

The gulf1storage cession is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1storage cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| storage ref | str | 10 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Claims team.
