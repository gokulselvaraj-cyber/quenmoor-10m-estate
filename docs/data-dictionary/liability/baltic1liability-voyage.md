# Baltic1Liability Voyage

Finance reconciles the baltic1liability voyage totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1liability voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| liability ref | str | 12 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| line count | int | 5 |
| quantity | int | 9 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |

Owner: Finance team.
