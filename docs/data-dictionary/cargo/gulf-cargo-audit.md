# Gulf Cargo Audit

The gulf cargo audit is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf cargo audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| cargo ref | str | 12 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| status code | code | 3 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
