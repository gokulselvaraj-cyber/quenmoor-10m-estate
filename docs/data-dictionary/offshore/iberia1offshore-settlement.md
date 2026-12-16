# Iberia1Offshore Settlement

The iberia1offshore settlement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1offshore settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| offshore ref | str | 12 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| contact email | str | 80 |
| container count | int | 5 |

Owner: Reinsurance team.
