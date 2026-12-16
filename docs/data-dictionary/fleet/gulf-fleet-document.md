# Gulf Fleet Document

Finance reconciles the gulf fleet document totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf fleet document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| fleet ref | str | 16 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| insured name | str | 60 |

Owner: Reinsurance team.
