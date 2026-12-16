# Nordic Project Inspection

Every change to a nordic project inspection is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic project inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| project ref | str | 12 |
| contact email | str | 80 |
| container count | int | 5 |
| quantity | int | 9 |
| peril code | code | 4 |
| insured name | str | 60 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |

Owner: Finance team.
