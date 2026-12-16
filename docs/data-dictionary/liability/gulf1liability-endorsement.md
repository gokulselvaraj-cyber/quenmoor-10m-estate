# Gulf1Liability Endorsement

Every change to a gulf1liability endorsement is written to the audit table with the user id and a timestamp.
The gulf1liability endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| liability ref | str | 10 |
| cargo class | code | 4 |
| container count | int | 5 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| status code | code | 3 |

Owner: Finance team.
