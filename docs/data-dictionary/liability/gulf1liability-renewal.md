# Gulf1Liability Renewal

Underwriting authority limits apply to the gulf1liability renewal; amounts above the limit go to a referral queue.
Every change to a gulf1liability renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| liability ref | str | 16 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| created by | str | 12 |
| peril code | code | 4 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
