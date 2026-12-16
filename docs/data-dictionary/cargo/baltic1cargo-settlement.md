# Baltic1Cargo Settlement

Finance reconciles the baltic1cargo settlement totals against the ledger at the end of each period.
The nightly batch picks up open baltic1cargo settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| cargo ref | str | 10 |
| insured name | str | 60 |
| peril code | code | 4 |
| status code | code | 3 |
| created by | str | 12 |
| tax amount | dec | 13 |
| container count | int | 5 |
| approved flag | bool | 1 |

Owner: Operations team.
