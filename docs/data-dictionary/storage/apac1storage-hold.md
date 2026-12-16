# Apac1Storage Hold

Underwriting authority limits apply to the apac1storage hold; amounts above the limit go to a referral queue.
Finance reconciles the apac1storage hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| storage ref | str | 12 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| effective date | date | 8 |
| container count | int | 5 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| status code | code | 3 |
| insured name | str | 60 |

Owner: Finance team.
