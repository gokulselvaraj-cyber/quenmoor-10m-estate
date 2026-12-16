# Amer Liability Policy

The nightly batch picks up open amer liability policy records and carries them into the bordereau extract.
Every change to a amer liability policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| liability ref | str | 12 |
| insured name | str | 60 |
| cargo class | code | 4 |
| remarks | str | 120 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| status code | code | 3 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |

Owner: Operations team.
