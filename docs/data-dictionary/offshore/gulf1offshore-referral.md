# Gulf1Offshore Referral

Underwriting authority limits apply to the gulf1offshore referral; amounts above the limit go to a referral queue.
Every change to a gulf1offshore referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| offshore ref | str | 12 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |

Owner: Reinsurance team.
