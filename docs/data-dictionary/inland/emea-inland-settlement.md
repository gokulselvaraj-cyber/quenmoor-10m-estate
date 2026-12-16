# Emea Inland Settlement

Finance reconciles the emea inland settlement totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea inland settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| inland ref | str | 16 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| priority | int | 3 |
| line count | int | 5 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| insured name | str | 60 |

Owner: Reinsurance team.
