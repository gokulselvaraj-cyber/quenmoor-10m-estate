# Nordic1Liability Journal

Every change to a nordic1liability journal is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1liability journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| liability ref | str | 10 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| contact email | str | 80 |
| line count | int | 5 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |

Owner: Claims team.
