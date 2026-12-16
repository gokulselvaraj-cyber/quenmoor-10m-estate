# Nordic Reinsurance Exposure

Finance reconciles the nordic reinsurance exposure totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic reinsurance exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| reinsurance ref | str | 16 |
| priority | int | 3 |
| cargo class | code | 4 |
| created by | str | 12 |
| expiry date | date | 8 |
| line count | int | 5 |
| sum insured | dec | 15 |
| country code | code | 2 |

Owner: Claims team.
