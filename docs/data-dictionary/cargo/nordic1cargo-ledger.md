# Nordic1Cargo Ledger

The nordic1cargo ledger is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1cargo ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| cargo ref | str | 10 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| treaty ref | str | 12 |

Owner: Finance team.
