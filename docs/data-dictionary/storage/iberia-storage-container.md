# Iberia Storage Container

Underwriting authority limits apply to the iberia storage container; amounts above the limit go to a referral queue.
Finance reconciles the iberia storage container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| storage ref | str | 16 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |

Owner: Claims team.
