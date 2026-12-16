# Iberia Marine Ledger

Finance reconciles the iberia marine ledger totals against the ledger at the end of each period.
The nightly batch picks up open iberia marine ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| marine ref | str | 16 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| quantity | int | 9 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
