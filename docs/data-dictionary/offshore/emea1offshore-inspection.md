# Emea1Offshore Inspection

Underwriting authority limits apply to the emea1offshore inspection; amounts above the limit go to a referral queue.
Finance reconciles the emea1offshore inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| offshore ref | str | 10 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| quantity | int | 9 |
| currency code | code | 3 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |

Owner: Operations team.
