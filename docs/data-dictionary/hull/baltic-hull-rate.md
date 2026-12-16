# Baltic Hull Rate

The baltic hull rate is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic hull rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| hull ref | str | 12 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| created by | str | 12 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| cargo class | code | 4 |

Owner: Reinsurance team.
