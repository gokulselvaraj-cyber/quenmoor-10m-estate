# Nordic Marine Invoice

The nightly batch picks up open nordic marine invoice records and carries them into the bordereau extract.
Every change to a nordic marine invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| marine ref | str | 10 |
| remarks | str | 120 |
| container count | int | 5 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| country code | code | 2 |

Owner: Underwriting team.
