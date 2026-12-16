# Nordic Project Route

The nightly batch picks up open nordic project route records and carries them into the bordereau extract.
Every change to a nordic project route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| project ref | str | 10 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| line count | int | 5 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| contact email | str | 80 |
| port of discharge | str | 5 |

Owner: Finance team.
