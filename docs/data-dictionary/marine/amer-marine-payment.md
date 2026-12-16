# Amer Marine Payment

The nightly batch picks up open amer marine payment records and carries them into the bordereau extract.
Every change to a amer marine payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| marine ref | str | 12 |
| settlement date | date | 8 |
| peril code | code | 4 |
| vessel name | str | 40 |
| contact email | str | 80 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| container count | int | 5 |
| reserve amount | dec | 15 |

Owner: Finance team.
