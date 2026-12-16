# Emea2Fleet Surveyor

Every change to a emea2fleet surveyor is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea2fleet surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| fleet ref | str | 10 |
| currency code | code | 3 |
| peril code | code | 4 |
| created ts | ts | 26 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| quantity | int | 9 |

Owner: Finance team.
