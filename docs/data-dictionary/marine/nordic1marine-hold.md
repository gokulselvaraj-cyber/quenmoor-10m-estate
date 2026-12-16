# Nordic1Marine Hold

The nightly batch picks up open nordic1marine hold records and carries them into the bordereau extract.
Every change to a nordic1marine hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| marine ref | str | 10 |
| created by | str | 12 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| contact email | str | 80 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| expiry date | date | 8 |

Owner: Reinsurance team.
