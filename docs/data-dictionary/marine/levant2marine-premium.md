# Levant2Marine Premium

Every change to a levant2marine premium is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant2marine premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| marine ref | str | 10 |
| status code | code | 3 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| currency code | code | 3 |
| vessel name | str | 40 |

Owner: Finance team.
