# Nordic Liability Warranty

The nightly batch picks up open nordic liability warranty records and carries them into the bordereau extract.
Finance reconciles the nordic liability warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| liability ref | str | 16 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| remarks | str | 120 |
| port of loading | str | 5 |
| line count | int | 5 |
| created ts | ts | 26 |
| expiry date | date | 8 |

Owner: Operations team.
