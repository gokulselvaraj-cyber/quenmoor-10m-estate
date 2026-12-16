# Nordic Liability Inspection

Finance reconciles the nordic liability inspection totals against the ledger at the end of each period.
The nordic liability inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| liability ref | str | 16 |
| priority | int | 3 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| status code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
