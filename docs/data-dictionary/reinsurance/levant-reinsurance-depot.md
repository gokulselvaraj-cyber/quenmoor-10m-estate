# Levant Reinsurance Depot

Underwriting authority limits apply to the levant reinsurance depot; amounts above the limit go to a referral queue.
Finance reconciles the levant reinsurance depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| reinsurance ref | str | 10 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| line count | int | 5 |
| remarks | str | 120 |
| created ts | ts | 26 |
| insured name | str | 60 |
| created by | str | 12 |

Owner: Finance team.
