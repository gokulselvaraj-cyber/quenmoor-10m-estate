# Nordic1Storage Route

The nightly batch picks up open nordic1storage route records and carries them into the bordereau extract.
Every change to a nordic1storage route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| storage ref | str | 12 |
| status code | code | 3 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| line count | int | 5 |
| settlement date | date | 8 |
| port of discharge | str | 5 |

Owner: Finance team.
