# Nordic Project Clause

Finance reconciles the nordic project clause totals against the ledger at the end of each period.
The nightly batch picks up open nordic project clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| project ref | str | 10 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| priority | int | 3 |
| effective date | date | 8 |

Owner: Claims team.
