# Nordic1Inland Premium

Finance reconciles the nordic1inland premium totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1inland premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| inland ref | str | 12 |
| peril code | code | 4 |
| remarks | str | 120 |
| status code | code | 3 |
| quantity | int | 9 |
| country code | code | 2 |
| rate pct | dec | 7 |
| priority | int | 3 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Operations team.
