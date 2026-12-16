# Emea1Storage Limit

Underwriting authority limits apply to the emea1storage limit; amounts above the limit go to a referral queue.
Finance reconciles the emea1storage limit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| storage ref | str | 10 |
| rate pct | dec | 7 |
| status code | code | 3 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| insured name | str | 60 |

Owner: Operations team.
