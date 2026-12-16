# Levant Liability Reconciliation

Every change to a levant liability reconciliation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant liability reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| liability ref | str | 12 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Claims team.
