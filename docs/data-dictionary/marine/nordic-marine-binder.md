# Nordic Marine Binder

Finance reconciles the nordic marine binder totals against the ledger at the end of each period.
The nightly batch picks up open nordic marine binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| marine ref | str | 16 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| country code | code | 2 |
| created ts | ts | 26 |

Owner: Claims team.
