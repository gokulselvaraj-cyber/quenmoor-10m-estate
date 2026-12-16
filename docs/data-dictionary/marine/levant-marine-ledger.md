# Levant Marine Ledger

Finance reconciles the levant marine ledger totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant marine ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| marine ref | str | 16 |
| expiry date | date | 8 |
| line count | int | 5 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| priority | int | 3 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| effective date | date | 8 |
| broker ref | str | 14 |
| created by | str | 12 |

Owner: Underwriting team.
