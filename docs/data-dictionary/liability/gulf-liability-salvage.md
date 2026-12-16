# Gulf Liability Salvage

Finance reconciles the gulf liability salvage totals against the ledger at the end of each period.
The nightly batch picks up open gulf liability salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| liability ref | str | 10 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
