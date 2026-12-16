# Broker Container

Finance reconciles the broker container totals against the ledger at the end of each period.
Underwriting authority limits apply to the broker container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| broker ref | str | 10 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| priority | int | 3 |

Owner: Underwriting team.
