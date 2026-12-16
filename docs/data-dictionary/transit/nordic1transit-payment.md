# Nordic1Transit Payment

Underwriting authority limits apply to the nordic1transit payment; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1transit payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| transit ref | str | 10 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| priority | int | 3 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| currency code | code | 3 |

Owner: Underwriting team.
