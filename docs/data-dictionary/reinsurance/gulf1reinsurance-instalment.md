# Gulf1Reinsurance Instalment

Finance reconciles the gulf1reinsurance instalment totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1reinsurance instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| reinsurance ref | str | 10 |
| effective date | date | 8 |
| container count | int | 5 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| net amount | dec | 15 |

Owner: Underwriting team.
