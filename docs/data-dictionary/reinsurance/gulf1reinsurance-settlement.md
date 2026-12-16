# Gulf1Reinsurance Settlement

Finance reconciles the gulf1reinsurance settlement totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1reinsurance settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| reinsurance ref | str | 16 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| port of discharge | str | 5 |
| country code | code | 2 |
| contact email | str | 80 |
| priority | int | 3 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| status code | code | 3 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |

Owner: Operations team.
