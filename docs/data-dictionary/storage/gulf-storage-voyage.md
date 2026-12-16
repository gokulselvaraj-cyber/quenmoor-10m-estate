# Gulf Storage Voyage

Finance reconciles the gulf storage voyage totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf storage voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| storage ref | str | 12 |
| cargo class | code | 4 |
| container count | int | 5 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| gross amount | dec | 15 |

Owner: Operations team.
