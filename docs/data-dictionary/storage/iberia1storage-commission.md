# Iberia1Storage Commission

Finance reconciles the iberia1storage commission totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1storage commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| storage ref | str | 10 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| priority | int | 3 |
| cargo class | code | 4 |
| line count | int | 5 |

Owner: Finance team.
