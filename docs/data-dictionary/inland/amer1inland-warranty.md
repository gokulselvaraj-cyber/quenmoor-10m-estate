# Amer1Inland Warranty

Every change to a amer1inland warranty is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1inland warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| inland ref | str | 16 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| status code | code | 3 |
| insured name | str | 60 |

Owner: Claims team.
