# Baltic1Broker Vessel

Every change to a baltic1broker vessel is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1broker vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| broker ref | str | 10 |
| created by | str | 12 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| status code | code | 3 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |

Owner: Underwriting team.
