# Baltic1Marine Treaty

The baltic1marine treaty is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1marine treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| marine ref | str | 16 |
| port of loading | str | 5 |
| effective date | date | 8 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| created by | str | 12 |
| container count | int | 5 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| priority | int | 3 |

Owner: Operations team.
