# Gulf1Storage Peril

Finance reconciles the gulf1storage peril totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1storage peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| storage ref | str | 16 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| status code | code | 3 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| created by | str | 12 |
| insured name | str | 60 |

Owner: Finance team.
