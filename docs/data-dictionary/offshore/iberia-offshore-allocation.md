# Iberia Offshore Allocation

Finance reconciles the iberia offshore allocation totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia offshore allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| offshore ref | str | 16 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| created by | str | 12 |
| line count | int | 5 |
| net amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Finance team.
