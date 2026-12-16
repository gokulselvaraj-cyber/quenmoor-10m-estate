# Emea Fleet Premium

Underwriting authority limits apply to the emea fleet premium; amounts above the limit go to a referral queue.
Every change to a emea fleet premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| fleet ref | str | 16 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| contact email | str | 80 |
| status code | code | 3 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |

Owner: Underwriting team.
