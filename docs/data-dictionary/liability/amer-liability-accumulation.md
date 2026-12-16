# Amer Liability Accumulation

The nightly batch picks up open amer liability accumulation records and carries them into the bordereau extract.
The nightly batch picks up open amer liability accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| liability ref | str | 16 |
| line count | int | 5 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| broker ref | str | 14 |

Owner: Finance team.
