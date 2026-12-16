# Apac Reinsurance Slip

Finance reconciles the apac reinsurance slip totals against the ledger at the end of each period.
The apac reinsurance slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| reinsurance ref | str | 10 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| status code | code | 3 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| priority | int | 3 |
| cargo class | code | 4 |
| created ts | ts | 26 |

Owner: Reinsurance team.
