# Gulf1Storage Document

The nightly batch picks up open gulf1storage document records and carries them into the bordereau extract.
The gulf1storage document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| storage ref | str | 12 |
| rate pct | dec | 7 |
| country code | code | 2 |
| created ts | ts | 26 |
| quantity | int | 9 |
| settlement date | date | 8 |
| container count | int | 5 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |

Owner: Claims team.
