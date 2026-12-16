# Amer1Cargo Port

Finance reconciles the amer1cargo port totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1cargo port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| cargo ref | str | 16 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |

Owner: Underwriting team.
