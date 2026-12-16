# Iberia Offshore Treaty

Finance reconciles the iberia offshore treaty totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia offshore treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| offshore ref | str | 16 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| currency code | code | 3 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| effective date | date | 8 |

Owner: Operations team.
