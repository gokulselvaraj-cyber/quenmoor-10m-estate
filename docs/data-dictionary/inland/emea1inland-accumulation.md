# Emea1Inland Accumulation

Underwriting authority limits apply to the emea1inland accumulation; amounts above the limit go to a referral queue.
Finance reconciles the emea1inland accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| inland ref | str | 16 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| quantity | int | 9 |

Owner: Reinsurance team.
