# Gulf1Cargo Reconciliation

The gulf1cargo reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1cargo reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| cargo ref | str | 12 |
| insured name | str | 60 |
| effective date | date | 8 |
| line count | int | 5 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
