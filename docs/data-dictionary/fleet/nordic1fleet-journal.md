# Nordic1Fleet Journal

Every change to a nordic1fleet journal is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1fleet journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| fleet ref | str | 10 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| insured name | str | 60 |
| created ts | ts | 26 |

Owner: Finance team.
