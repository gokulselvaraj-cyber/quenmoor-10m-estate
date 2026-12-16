# Emea Inland Quote

The emea inland quote is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea inland quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| inland ref | str | 10 |
| country code | code | 2 |
| line count | int | 5 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| peril code | code | 4 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| created ts | ts | 26 |

Owner: Claims team.
