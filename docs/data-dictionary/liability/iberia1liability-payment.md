# Iberia1Liability Payment

The nightly batch picks up open iberia1liability payment records and carries them into the bordereau extract.
Every change to a iberia1liability payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| liability ref | str | 10 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| remarks | str | 120 |
| cargo class | code | 4 |
| quantity | int | 9 |
| sum insured | dec | 15 |

Owner: Finance team.
