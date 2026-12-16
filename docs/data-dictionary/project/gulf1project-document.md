# Gulf1Project Document

Finance reconciles the gulf1project document totals against the ledger at the end of each period.
The nightly batch picks up open gulf1project document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| project ref | str | 16 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| created by | str | 12 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |

Owner: Finance team.
