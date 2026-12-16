# Levant2Storage Ledger

Underwriting authority limits apply to the levant2storage ledger; amounts above the limit go to a referral queue.
Finance reconciles the levant2storage ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| storage ref | str | 16 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| remarks | str | 120 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| quantity | int | 9 |

Owner: Underwriting team.
