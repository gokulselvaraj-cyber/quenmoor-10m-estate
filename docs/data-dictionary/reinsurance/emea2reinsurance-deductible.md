# Emea2Reinsurance Deductible

Finance reconciles the emea2reinsurance deductible totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2reinsurance deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| reinsurance ref | str | 12 |
| expiry date | date | 8 |
| country code | code | 2 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| priority | int | 3 |

Owner: Operations team.
