# Emea1Cargo Bordereau

The emea1cargo bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1cargo bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| cargo ref | str | 12 |
| expiry date | date | 8 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| country code | code | 2 |
| status code | code | 3 |

Owner: Operations team.
