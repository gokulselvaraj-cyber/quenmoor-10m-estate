# Nordic1Transit Manifest

Underwriting authority limits apply to the nordic1transit manifest; amounts above the limit go to a referral queue.
Every change to a nordic1transit manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| transit ref | str | 10 |
| treaty ref | str | 12 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| contact email | str | 80 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |

Owner: Operations team.
