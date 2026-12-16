# Emea1Liability Voyage

Underwriting authority limits apply to the emea1liability voyage; amounts above the limit go to a referral queue.
Finance reconciles the emea1liability voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| liability ref | str | 12 |
| updated ts | ts | 26 |
| container count | int | 5 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| priority | int | 3 |

Owner: Reinsurance team.
