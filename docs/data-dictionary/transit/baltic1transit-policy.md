# Baltic1Transit Policy

Finance reconciles the baltic1transit policy totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1transit policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| transit ref | str | 10 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| contact email | str | 80 |
| country code | code | 2 |

Owner: Reinsurance team.
