# Nordic1Project Port

Every change to a nordic1project port is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1project port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| project ref | str | 10 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| status code | code | 3 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |

Owner: Finance team.
