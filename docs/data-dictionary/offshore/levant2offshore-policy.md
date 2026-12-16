# Levant2Offshore Policy

The nightly batch picks up open levant2offshore policy records and carries them into the bordereau extract.
Every change to a levant2offshore policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| offshore ref | str | 12 |
| status code | code | 3 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| contact email | str | 80 |

Owner: Operations team.
