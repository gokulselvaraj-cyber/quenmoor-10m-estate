# Amer Reinsurance Policy

Finance reconciles the amer reinsurance policy totals against the ledger at the end of each period.
The amer reinsurance policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| reinsurance ref | str | 12 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| created by | str | 12 |
| status code | code | 3 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| line count | int | 5 |
| cargo class | code | 4 |

Owner: Reinsurance team.
