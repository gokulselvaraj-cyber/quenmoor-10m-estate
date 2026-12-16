# Emea1Inland Audit

Finance reconciles the emea1inland audit totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1inland audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| inland ref | str | 10 |
| line count | int | 5 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| gross amount | dec | 15 |

Owner: Claims team.
