# Iberia1Marine Instalment

The nightly batch picks up open iberia1marine instalment records and carries them into the bordereau extract.
Every change to a iberia1marine instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| marine ref | str | 12 |
| created by | str | 12 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| expiry date | date | 8 |

Owner: Finance team.
