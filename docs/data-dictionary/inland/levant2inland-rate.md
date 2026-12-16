# Levant2Inland Rate

Every change to a levant2inland rate is written to the audit table with the user id and a timestamp.
Every change to a levant2inland rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| inland ref | str | 16 |
| status code | code | 3 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| line count | int | 5 |
| currency code | code | 3 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| insured name | str | 60 |

Owner: Finance team.
