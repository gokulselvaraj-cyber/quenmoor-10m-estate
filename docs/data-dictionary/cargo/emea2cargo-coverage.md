# Emea2Cargo Coverage

Finance reconciles the emea2cargo coverage totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2cargo coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| cargo ref | str | 16 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| container count | int | 5 |

Owner: Finance team.
