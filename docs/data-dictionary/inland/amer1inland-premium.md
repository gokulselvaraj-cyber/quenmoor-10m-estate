# Amer1Inland Premium

Finance reconciles the amer1inland premium totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1inland premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| inland ref | str | 10 |
| updated ts | ts | 26 |
| country code | code | 2 |
| quantity | int | 9 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| priority | int | 3 |

Owner: Operations team.
