# Emea1Liability Audit

Finance reconciles the emea1liability audit totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1liability audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| liability ref | str | 10 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| contact email | str | 80 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |

Owner: Claims team.
