# Apac Inland Carrier

Finance reconciles the apac inland carrier totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac inland carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| inland ref | str | 10 |
| port of loading | str | 5 |
| line count | int | 5 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| insured name | str | 60 |
| created ts | ts | 26 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
