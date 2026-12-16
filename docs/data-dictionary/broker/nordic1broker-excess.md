# Nordic1Broker Excess

Finance reconciles the nordic1broker excess totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1broker excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| broker ref | str | 10 |
| country code | code | 2 |
| contact email | str | 80 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| line count | int | 5 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| cargo class | code | 4 |

Owner: Claims team.
