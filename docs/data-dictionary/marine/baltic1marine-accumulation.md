# Baltic1Marine Accumulation

Underwriting authority limits apply to the baltic1marine accumulation; amounts above the limit go to a referral queue.
Finance reconciles the baltic1marine accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| marine ref | str | 16 |
| created ts | ts | 26 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| net amount | dec | 15 |

Owner: Underwriting team.
