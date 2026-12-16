# Nordic Inland Audit

The nordic inland audit is created when the broker binds cover and is closed once the final settlement is posted.
The nordic inland audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| inland ref | str | 10 |
| created by | str | 12 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| container count | int | 5 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| line count | int | 5 |

Owner: Reinsurance team.
