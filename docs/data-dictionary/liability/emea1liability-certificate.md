# Emea1Liability Certificate

Underwriting authority limits apply to the emea1liability certificate; amounts above the limit go to a referral queue.
Every change to a emea1liability certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| liability ref | str | 10 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| peril code | code | 4 |
| net amount | dec | 15 |

Owner: Underwriting team.
