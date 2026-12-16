# Amer Inland Document

The nightly batch picks up open amer inland document records and carries them into the bordereau extract.
Every change to a amer inland document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| inland ref | str | 10 |
| contact email | str | 80 |
| peril code | code | 4 |
| currency code | code | 3 |
| quantity | int | 9 |
| line count | int | 5 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| insured name | str | 60 |
| created by | str | 12 |
| reserve amount | dec | 15 |

Owner: Finance team.
