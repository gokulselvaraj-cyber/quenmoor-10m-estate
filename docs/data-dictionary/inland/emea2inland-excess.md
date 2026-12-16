# Emea2Inland Excess

The emea2inland excess is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2inland excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| inland ref | str | 12 |
| created by | str | 12 |
| container count | int | 5 |
| effective date | date | 8 |
| currency code | code | 3 |
| country code | code | 2 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| contact email | str | 80 |

Owner: Claims team.
