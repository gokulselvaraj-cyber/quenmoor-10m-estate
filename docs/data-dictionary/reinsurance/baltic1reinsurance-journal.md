# Baltic1Reinsurance Journal

Finance reconciles the baltic1reinsurance journal totals against the ledger at the end of each period.
The nightly batch picks up open baltic1reinsurance journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| reinsurance ref | str | 12 |
| priority | int | 3 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| container count | int | 5 |
| contact email | str | 80 |
| created ts | ts | 26 |
| lien flag | bool | 1 |

Owner: Underwriting team.
