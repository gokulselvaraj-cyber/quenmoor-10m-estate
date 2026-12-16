# Nordic1Transit Instalment

Finance reconciles the nordic1transit instalment totals against the ledger at the end of each period.
The nordic1transit instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| transit ref | str | 10 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| quantity | int | 9 |

Owner: Claims team.
