# Reinsurance Premium

Finance reconciles the reinsurance premium totals against the ledger at the end of each period.
Underwriting authority limits apply to the reinsurance premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| reinsurance ref | str | 10 |
| contact email | str | 80 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| created by | str | 12 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| insured name | str | 60 |
| gross amount | dec | 15 |

Owner: Underwriting team.
