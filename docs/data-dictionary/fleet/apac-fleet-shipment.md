# Apac Fleet Shipment

Finance reconciles the apac fleet shipment totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac fleet shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| fleet ref | str | 10 |
| lien flag | bool | 1 |
| country code | code | 2 |
| created ts | ts | 26 |
| priority | int | 3 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| sum insured | dec | 15 |

Owner: Finance team.
