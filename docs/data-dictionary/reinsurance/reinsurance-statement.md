# Reinsurance Statement

The reinsurance statement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the reinsurance statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| reinsurance ref | str | 12 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| vessel name | str | 40 |
| country code | code | 2 |
| status code | code | 3 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |

Owner: Operations team.
