# Emea Cargo Commission

Finance reconciles the emea cargo commission totals against the ledger at the end of each period.
The emea cargo commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| cargo ref | str | 10 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| line count | int | 5 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| voyage ref | str | 16 |

Owner: Underwriting team.
