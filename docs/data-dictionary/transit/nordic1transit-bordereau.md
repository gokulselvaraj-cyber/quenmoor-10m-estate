# Nordic1Transit Bordereau

Finance reconciles the nordic1transit bordereau totals against the ledger at the end of each period.
The nordic1transit bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| transit ref | str | 10 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| vessel name | str | 40 |

Owner: Reinsurance team.
