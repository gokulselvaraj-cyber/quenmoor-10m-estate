# Amer1Storage Settlement

Finance reconciles the amer1storage settlement totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1storage settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| storage ref | str | 12 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| container count | int | 5 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| country code | code | 2 |
| gross weight kg | dec | 11 |

Owner: Finance team.
