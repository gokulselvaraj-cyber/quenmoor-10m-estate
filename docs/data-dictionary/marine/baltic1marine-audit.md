# Baltic1Marine Audit

Underwriting authority limits apply to the baltic1marine audit; amounts above the limit go to a referral queue.
Finance reconciles the baltic1marine audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| marine ref | str | 16 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| port of discharge | str | 5 |

Owner: Underwriting team.
