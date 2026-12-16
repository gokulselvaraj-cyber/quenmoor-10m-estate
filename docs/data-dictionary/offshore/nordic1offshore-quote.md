# Nordic1Offshore Quote

Every change to a nordic1offshore quote is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1offshore quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| offshore ref | str | 10 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
