# Gulf1Project Hold

Finance reconciles the gulf1project hold totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1project hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| project ref | str | 16 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| net amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Operations team.
