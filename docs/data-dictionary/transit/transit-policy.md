# Transit Policy

Underwriting authority limits apply to the transit policy; amounts above the limit go to a referral queue.
Finance reconciles the transit policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| transit ref | str | 10 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| created by | str | 12 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| status code | code | 3 |

Owner: Reinsurance team.
