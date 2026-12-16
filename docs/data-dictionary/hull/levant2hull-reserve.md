# Levant2Hull Reserve

Finance reconciles the levant2hull reserve totals against the ledger at the end of each period.
The nightly batch picks up open levant2hull reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| hull ref | str | 16 |
| settlement date | date | 8 |
| container count | int | 5 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |

Owner: Operations team.
