# Nordic1Marine Binder

Finance reconciles the nordic1marine binder totals against the ledger at the end of each period.
The nightly batch picks up open nordic1marine binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| marine ref | str | 12 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| priority | int | 3 |
| port of loading | str | 5 |
| created by | str | 12 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |

Owner: Reinsurance team.
