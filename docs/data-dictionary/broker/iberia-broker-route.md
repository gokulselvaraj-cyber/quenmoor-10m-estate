# Iberia Broker Route

Underwriting authority limits apply to the iberia broker route; amounts above the limit go to a referral queue.
Finance reconciles the iberia broker route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| broker ref | str | 12 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| container count | int | 5 |
| contact email | str | 80 |
| updated ts | ts | 26 |

Owner: Underwriting team.
