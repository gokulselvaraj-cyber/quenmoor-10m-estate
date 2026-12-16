# Apac1Marine Premium

Every change to a apac1marine premium is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1marine premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| marine ref | str | 16 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| status code | code | 3 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| country code | code | 2 |
| reserve amount | dec | 15 |

Owner: Operations team.
