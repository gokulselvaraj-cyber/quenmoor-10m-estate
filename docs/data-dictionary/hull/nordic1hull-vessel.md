# Nordic1Hull Vessel

Finance reconciles the nordic1hull vessel totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1hull vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| hull ref | str | 16 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| priority | int | 3 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Claims team.
