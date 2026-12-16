# Nordic1Liability Referral

Every change to a nordic1liability referral is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1liability referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| liability ref | str | 12 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| net amount | dec | 15 |

Owner: Reinsurance team.
