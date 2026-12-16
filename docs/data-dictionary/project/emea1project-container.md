# Emea1Project Container

Underwriting authority limits apply to the emea1project container; amounts above the limit go to a referral queue.
Finance reconciles the emea1project container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| project ref | str | 10 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| insured name | str | 60 |
| created ts | ts | 26 |
| lien flag | bool | 1 |

Owner: Operations team.
