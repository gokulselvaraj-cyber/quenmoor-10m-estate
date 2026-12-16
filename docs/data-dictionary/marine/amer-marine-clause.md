# Amer Marine Clause

Every change to a amer marine clause is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer marine clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| marine ref | str | 16 |
| net amount | dec | 15 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| status code | code | 3 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |

Owner: Operations team.
