# Baltic Storage Document

Finance reconciles the baltic storage document totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic storage document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| storage ref | str | 10 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| quantity | int | 9 |
| currency code | code | 3 |
| effective date | date | 8 |
| priority | int | 3 |

Owner: Claims team.
