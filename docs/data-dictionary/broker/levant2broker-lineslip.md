# Levant2Broker Lineslip

Finance reconciles the levant2broker lineslip totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2broker lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| broker ref | str | 12 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| status code | code | 3 |
| remarks | str | 120 |
| line count | int | 5 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| insured name | str | 60 |
| country code | code | 2 |
| rate pct | dec | 7 |

Owner: Finance team.
