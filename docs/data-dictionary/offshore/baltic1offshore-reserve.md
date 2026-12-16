# Baltic1Offshore Reserve

The nightly batch picks up open baltic1offshore reserve records and carries them into the bordereau extract.
The baltic1offshore reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| offshore ref | str | 10 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| currency code | code | 3 |
| container count | int | 5 |
| line count | int | 5 |
| approved flag | bool | 1 |
| created by | str | 12 |

Owner: Claims team.
