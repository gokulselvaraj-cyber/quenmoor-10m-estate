# Levant2Cargo Ledger

Underwriting authority limits apply to the levant2cargo ledger; amounts above the limit go to a referral queue.
Every change to a levant2cargo ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| cargo ref | str | 16 |
| quantity | int | 9 |
| country code | code | 2 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| created by | str | 12 |

Owner: Claims team.
