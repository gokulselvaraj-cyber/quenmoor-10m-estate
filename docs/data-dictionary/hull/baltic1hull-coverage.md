# Baltic1Hull Coverage

The baltic1hull coverage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1hull coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| hull ref | str | 10 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| created by | str | 12 |
| peril code | code | 4 |
| remarks | str | 120 |
| quantity | int | 9 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
