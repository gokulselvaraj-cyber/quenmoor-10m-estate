# Baltic1Fleet Insured

Finance reconciles the baltic1fleet insured totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1fleet insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| fleet ref | str | 16 |
| contact email | str | 80 |
| port of loading | str | 5 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |

Owner: Underwriting team.
