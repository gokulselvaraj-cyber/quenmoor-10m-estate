# Nordic1Broker Journal

Every change to a nordic1broker journal is written to the audit table with the user id and a timestamp.
The nordic1broker journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| broker ref | str | 10 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| insured name | str | 60 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| created ts | ts | 26 |

Owner: Underwriting team.
