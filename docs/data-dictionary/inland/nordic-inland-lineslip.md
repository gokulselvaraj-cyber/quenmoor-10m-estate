# Nordic Inland Lineslip

Every change to a nordic inland lineslip is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic inland lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| inland ref | str | 10 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| status code | code | 3 |
| treaty ref | str | 12 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| quantity | int | 9 |

Owner: Reinsurance team.
