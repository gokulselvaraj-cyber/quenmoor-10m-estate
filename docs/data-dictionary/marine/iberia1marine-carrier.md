# Iberia1Marine Carrier

Every change to a iberia1marine carrier is written to the audit table with the user id and a timestamp.
The iberia1marine carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| marine ref | str | 12 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| status code | code | 3 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| created by | str | 12 |
| line count | int | 5 |

Owner: Finance team.
