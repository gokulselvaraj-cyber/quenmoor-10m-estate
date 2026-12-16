# Nordic1Reinsurance Clause

The nightly batch picks up open nordic1reinsurance clause records and carries them into the bordereau extract.
The nordic1reinsurance clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| reinsurance ref | str | 16 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| quantity | int | 9 |
| reserve amount | dec | 15 |

Owner: Operations team.
