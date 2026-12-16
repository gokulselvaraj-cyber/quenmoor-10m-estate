# Nordic Reinsurance Accumulation

Finance reconciles the nordic reinsurance accumulation totals against the ledger at the end of each period.
The nordic reinsurance accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| reinsurance ref | str | 16 |
| priority | int | 3 |
| vessel name | str | 40 |
| line count | int | 5 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| container count | int | 5 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |

Owner: Reinsurance team.
