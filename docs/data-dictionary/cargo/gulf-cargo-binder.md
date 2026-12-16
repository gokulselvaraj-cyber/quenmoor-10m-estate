# Gulf Cargo Binder

Finance reconciles the gulf cargo binder totals against the ledger at the end of each period.
The nightly batch picks up open gulf cargo binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| cargo ref | str | 12 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| status code | code | 3 |
| line count | int | 5 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| tax amount | dec | 13 |

Owner: Operations team.
