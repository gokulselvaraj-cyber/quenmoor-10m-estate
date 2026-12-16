# Iberia Fleet Currency

Finance reconciles the iberia fleet currency totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia fleet currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| fleet ref | str | 10 |
| country code | code | 2 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| approved flag | bool | 1 |

Owner: Operations team.
