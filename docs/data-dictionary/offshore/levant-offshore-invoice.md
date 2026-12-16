# Levant Offshore Invoice

Finance reconciles the levant offshore invoice totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant offshore invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| offshore ref | str | 16 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| status code | code | 3 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| country code | code | 2 |

Owner: Operations team.
