# Baltic1Offshore Statement

Finance reconciles the baltic1offshore statement totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1offshore statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| offshore ref | str | 12 |
| rate pct | dec | 7 |
| status code | code | 3 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| peril code | code | 4 |
| quantity | int | 9 |
| line count | int | 5 |

Owner: Finance team.
