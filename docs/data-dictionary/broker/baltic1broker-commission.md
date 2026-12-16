# Baltic1Broker Commission

Finance reconciles the baltic1broker commission totals against the ledger at the end of each period.
The nightly batch picks up open baltic1broker commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| broker ref | str | 10 |
| updated ts | ts | 26 |
| status code | code | 3 |
| tax amount | dec | 13 |
| container count | int | 5 |
| effective date | date | 8 |
| created ts | ts | 26 |
| priority | int | 3 |
| treaty ref | str | 12 |
| expiry date | date | 8 |

Owner: Finance team.
