# Iberia1Liability Carrier

Underwriting authority limits apply to the iberia1liability carrier; amounts above the limit go to a referral queue.
Finance reconciles the iberia1liability carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| liability ref | str | 12 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| insured name | str | 60 |
| created ts | ts | 26 |
| peril code | code | 4 |
| status code | code | 3 |

Owner: Reinsurance team.
