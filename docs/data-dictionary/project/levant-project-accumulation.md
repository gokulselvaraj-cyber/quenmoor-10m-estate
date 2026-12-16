# Levant Project Accumulation

Underwriting authority limits apply to the levant project accumulation; amounts above the limit go to a referral queue.
Finance reconciles the levant project accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| project ref | str | 12 |
| quantity | int | 9 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| broker ref | str | 14 |

Owner: Underwriting team.
