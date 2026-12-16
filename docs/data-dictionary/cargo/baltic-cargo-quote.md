# Baltic Cargo Quote

Finance reconciles the baltic cargo quote totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic cargo quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| cargo ref | str | 12 |
| insured name | str | 60 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| line count | int | 5 |

Owner: Operations team.
