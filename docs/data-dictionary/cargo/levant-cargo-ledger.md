# Levant Cargo Ledger

Underwriting authority limits apply to the levant cargo ledger; amounts above the limit go to a referral queue.
Every change to a levant cargo ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| cargo ref | str | 16 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| port of loading | str | 5 |
| status code | code | 3 |
| quantity | int | 9 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| expiry date | date | 8 |

Owner: Finance team.
