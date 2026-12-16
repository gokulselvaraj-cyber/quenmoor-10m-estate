# Nordic Marine Treaty

Underwriting authority limits apply to the nordic marine treaty; amounts above the limit go to a referral queue.
Finance reconciles the nordic marine treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| marine ref | str | 10 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| country code | code | 2 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| effective date | date | 8 |

Owner: Reinsurance team.
