# Emea1Marine Invoice

Finance reconciles the emea1marine invoice totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1marine invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| marine ref | str | 16 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| created by | str | 12 |
| lien flag | bool | 1 |
| priority | int | 3 |
| created ts | ts | 26 |
| container count | int | 5 |

Owner: Reinsurance team.
