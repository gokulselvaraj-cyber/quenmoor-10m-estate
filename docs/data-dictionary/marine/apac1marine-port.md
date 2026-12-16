# Apac1Marine Port

Finance reconciles the apac1marine port totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1marine port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| marine ref | str | 10 |
| currency code | code | 3 |
| created by | str | 12 |
| line count | int | 5 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| insured name | str | 60 |

Owner: Finance team.
