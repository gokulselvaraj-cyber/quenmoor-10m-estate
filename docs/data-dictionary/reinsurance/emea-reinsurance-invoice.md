# Emea Reinsurance Invoice

Finance reconciles the emea reinsurance invoice totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea reinsurance invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| reinsurance ref | str | 12 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| container count | int | 5 |
| quantity | int | 9 |
| remarks | str | 120 |
| insured name | str | 60 |
| status code | code | 3 |

Owner: Underwriting team.
