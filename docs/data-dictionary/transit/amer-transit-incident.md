# Amer Transit Incident

Finance reconciles the amer transit incident totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer transit incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| transit ref | str | 12 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| insured name | str | 60 |
| vessel name | str | 40 |
| priority | int | 3 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| line count | int | 5 |

Owner: Underwriting team.
