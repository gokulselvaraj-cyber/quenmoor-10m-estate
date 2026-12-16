# Nordic Marine Document

Finance reconciles the nordic marine document totals against the ledger at the end of each period.
The nightly batch picks up open nordic marine document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| marine ref | str | 12 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| container count | int | 5 |
| port of loading | str | 5 |
| remarks | str | 120 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| insured name | str | 60 |

Owner: Reinsurance team.
