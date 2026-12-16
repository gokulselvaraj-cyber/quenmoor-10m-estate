# Gulf1Storage Reconciliation

The gulf1storage reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1storage reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| storage ref | str | 12 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| line count | int | 5 |
| deductible amount | dec | 15 |

Owner: Operations team.
