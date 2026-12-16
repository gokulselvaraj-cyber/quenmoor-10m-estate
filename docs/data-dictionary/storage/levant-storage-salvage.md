# Levant Storage Salvage

Finance reconciles the levant storage salvage totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant storage salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| storage ref | str | 16 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Finance team.
