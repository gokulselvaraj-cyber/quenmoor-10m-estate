# Iberia Inland Hold

Finance reconciles the iberia inland hold totals against the ledger at the end of each period.
The iberia inland hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| inland ref | str | 12 |
| country code | code | 2 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| created by | str | 12 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Claims team.
