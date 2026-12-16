# Gulf1Offshore Surveyor

Underwriting authority limits apply to the gulf1offshore surveyor; amounts above the limit go to a referral queue.
Every change to a gulf1offshore surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| offshore ref | str | 16 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| created by | str | 12 |
| voyage ref | str | 16 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| insured name | str | 60 |
| tax amount | dec | 13 |

Owner: Operations team.
