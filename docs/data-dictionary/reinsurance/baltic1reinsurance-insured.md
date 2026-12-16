# Baltic1Reinsurance Insured

Finance reconciles the baltic1reinsurance insured totals against the ledger at the end of each period.
The nightly batch picks up open baltic1reinsurance insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| reinsurance ref | str | 10 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| created by | str | 12 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| contact email | str | 80 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| settlement date | date | 8 |

Owner: Operations team.
