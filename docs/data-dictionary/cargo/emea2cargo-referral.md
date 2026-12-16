# Emea2Cargo Referral

Underwriting authority limits apply to the emea2cargo referral; amounts above the limit go to a referral queue.
Finance reconciles the emea2cargo referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| cargo ref | str | 12 |
| created by | str | 12 |
| container count | int | 5 |
| broker ref | str | 14 |
| insured name | str | 60 |
| priority | int | 3 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Finance team.
