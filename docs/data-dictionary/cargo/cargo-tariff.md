# Cargo Tariff

Finance reconciles the cargo tariff totals against the ledger at the end of each period.
Underwriting authority limits apply to the cargo tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| cargo ref | str | 12 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| line count | int | 5 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| currency code | code | 3 |

Owner: Reinsurance team.
