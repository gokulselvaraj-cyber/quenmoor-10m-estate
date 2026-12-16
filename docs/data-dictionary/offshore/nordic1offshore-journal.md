# Nordic1Offshore Journal

The nightly batch picks up open nordic1offshore journal records and carries them into the bordereau extract.
The nordic1offshore journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| offshore ref | str | 16 |
| container count | int | 5 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |

Owner: Underwriting team.
