# Levant2Liability Document

The nightly batch picks up open levant2liability document records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2liability document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| liability ref | str | 10 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| expiry date | date | 8 |

Owner: Operations team.
