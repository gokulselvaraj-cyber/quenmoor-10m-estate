# Nordic1Reinsurance Carrier

Finance reconciles the nordic1reinsurance carrier totals against the ledger at the end of each period.
Every change to a nordic1reinsurance carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| reinsurance ref | str | 10 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |

Owner: Underwriting team.
