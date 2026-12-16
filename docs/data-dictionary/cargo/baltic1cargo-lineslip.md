# Baltic1Cargo Lineslip

Finance reconciles the baltic1cargo lineslip totals against the ledger at the end of each period.
The nightly batch picks up open baltic1cargo lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| cargo ref | str | 10 |
| created by | str | 12 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| country code | code | 2 |
| currency code | code | 3 |
| contact email | str | 80 |

Owner: Underwriting team.
