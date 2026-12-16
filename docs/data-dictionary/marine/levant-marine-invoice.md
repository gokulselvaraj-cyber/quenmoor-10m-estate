# Levant Marine Invoice

Finance reconciles the levant marine invoice totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant marine invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| marine ref | str | 10 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |

Owner: Underwriting team.
