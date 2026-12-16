# Nordic1Broker Vessel

Underwriting authority limits apply to the nordic1broker vessel; amounts above the limit go to a referral queue.
Finance reconciles the nordic1broker vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| broker ref | str | 16 |
| priority | int | 3 |
| net amount | dec | 15 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| cargo class | code | 4 |

Owner: Claims team.
