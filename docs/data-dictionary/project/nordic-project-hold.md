# Nordic Project Hold

Finance reconciles the nordic project hold totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic project hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| project ref | str | 10 |
| tax amount | dec | 13 |
| priority | int | 3 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| created by | str | 12 |

Owner: Underwriting team.
