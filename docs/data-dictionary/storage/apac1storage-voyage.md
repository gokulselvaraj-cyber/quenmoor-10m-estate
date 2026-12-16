# Apac1Storage Voyage

Underwriting authority limits apply to the apac1storage voyage; amounts above the limit go to a referral queue.
Finance reconciles the apac1storage voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| storage ref | str | 16 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| remarks | str | 120 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| priority | int | 3 |

Owner: Finance team.
