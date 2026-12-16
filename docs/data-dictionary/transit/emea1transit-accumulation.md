# Emea1Transit Accumulation

Finance reconciles the emea1transit accumulation totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1transit accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| transit ref | str | 16 |
| voyage ref | str | 16 |
| country code | code | 2 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| currency code | code | 3 |
| status code | code | 3 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| insured name | str | 60 |

Owner: Underwriting team.
