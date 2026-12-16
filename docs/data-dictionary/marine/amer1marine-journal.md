# Amer1Marine Journal

Every change to a amer1marine journal is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1marine journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| marine ref | str | 10 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| remarks | str | 120 |
| gross amount | dec | 15 |

Owner: Finance team.
