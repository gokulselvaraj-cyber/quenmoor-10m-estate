# Gulf1Storage Payment

Finance reconciles the gulf1storage payment totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1storage payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| storage ref | str | 12 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |

Owner: Operations team.
