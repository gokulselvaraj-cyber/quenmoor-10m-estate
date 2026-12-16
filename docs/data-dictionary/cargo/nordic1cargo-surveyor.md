# Nordic1Cargo Surveyor

Every change to a nordic1cargo surveyor is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1cargo surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| cargo ref | str | 12 |
| contact email | str | 80 |
| broker ref | str | 14 |
| country code | code | 2 |
| remarks | str | 120 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
