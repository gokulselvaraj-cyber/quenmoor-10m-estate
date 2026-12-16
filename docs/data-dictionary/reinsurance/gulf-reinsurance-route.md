# Gulf Reinsurance Route

Finance reconciles the gulf reinsurance route totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf reinsurance route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| reinsurance ref | str | 10 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| currency code | code | 3 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| contact email | str | 80 |

Owner: Finance team.
