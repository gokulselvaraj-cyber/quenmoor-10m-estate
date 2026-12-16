# Emea1Hull Quote

Underwriting authority limits apply to the emea1hull quote; amounts above the limit go to a referral queue.
Finance reconciles the emea1hull quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| hull ref | str | 16 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |

Owner: Finance team.
