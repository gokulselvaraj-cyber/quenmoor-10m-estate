# Gulf Storage Commission

Finance reconciles the gulf storage commission totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf storage commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| storage ref | str | 16 |
| cargo class | code | 4 |
| country code | code | 2 |
| line count | int | 5 |
| container count | int | 5 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Finance team.
