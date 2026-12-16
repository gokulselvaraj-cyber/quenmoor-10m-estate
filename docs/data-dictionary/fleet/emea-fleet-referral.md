# Emea Fleet Referral

Underwriting authority limits apply to the emea fleet referral; amounts above the limit go to a referral queue.
Every change to a emea fleet referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| fleet ref | str | 10 |
| treaty ref | str | 12 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
