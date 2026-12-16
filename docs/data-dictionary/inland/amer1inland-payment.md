# Amer1Inland Payment

Underwriting authority limits apply to the amer1inland payment; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1inland payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| inland ref | str | 16 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| created by | str | 12 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| status code | code | 3 |
| lien flag | bool | 1 |
| contact email | str | 80 |

Owner: Claims team.
