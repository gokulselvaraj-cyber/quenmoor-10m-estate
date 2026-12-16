# Baltic Inland Port

Finance reconciles the baltic inland port totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic inland port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| inland ref | str | 10 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| cargo class | code | 4 |

Owner: Claims team.
