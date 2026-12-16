# Amer1Cargo Exclusion

Finance reconciles the amer1cargo exclusion totals against the ledger at the end of each period.
The nightly batch picks up open amer1cargo exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| cargo ref | str | 16 |
| currency code | code | 3 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| lien flag | bool | 1 |

Owner: Operations team.
