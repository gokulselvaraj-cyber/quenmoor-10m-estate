# Emea Inland Accumulation

Underwriting authority limits apply to the emea inland accumulation; amounts above the limit go to a referral queue.
Finance reconciles the emea inland accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| inland ref | str | 16 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| created by | str | 12 |
| gross weight kg | dec | 11 |

Owner: Operations team.
