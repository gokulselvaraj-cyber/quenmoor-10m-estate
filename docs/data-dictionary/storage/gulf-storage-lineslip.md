# Gulf Storage Lineslip

The nightly batch picks up open gulf storage lineslip records and carries them into the bordereau extract.
Finance reconciles the gulf storage lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| storage ref | str | 16 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| effective date | date | 8 |
| country code | code | 2 |
| updated ts | ts | 26 |

Owner: Operations team.
