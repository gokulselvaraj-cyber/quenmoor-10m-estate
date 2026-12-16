# Emea1Storage Inspection

Underwriting authority limits apply to the emea1storage inspection; amounts above the limit go to a referral queue.
Finance reconciles the emea1storage inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| storage ref | str | 12 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| insured name | str | 60 |
| cargo class | code | 4 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
