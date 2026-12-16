# Apac1Transit Renewal

Finance reconciles the apac1transit renewal totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1transit renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| transit ref | str | 12 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| container count | int | 5 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| currency code | code | 3 |

Owner: Underwriting team.
