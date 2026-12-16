# Emea Transit Payment

The nightly batch picks up open emea transit payment records and carries them into the bordereau extract.
Every change to a emea transit payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| transit ref | str | 12 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| currency code | code | 3 |
| created ts | ts | 26 |
| country code | code | 2 |
| tax amount | dec | 13 |
| created by | str | 12 |

Owner: Finance team.
