# Baltic1Liability Journal

Finance reconciles the baltic1liability journal totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1liability journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| liability ref | str | 12 |
| status code | code | 3 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| insured name | str | 60 |

Owner: Finance team.
