# Nordic1Liability Limit

Every change to a nordic1liability limit is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1liability limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| liability ref | str | 16 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| currency code | code | 3 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| country code | code | 2 |
| contact email | str | 80 |

Owner: Operations team.
