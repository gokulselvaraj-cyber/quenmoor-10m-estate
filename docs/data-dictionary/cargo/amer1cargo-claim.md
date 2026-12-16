# Amer1Cargo Claim

The nightly batch picks up open amer1cargo claim records and carries them into the bordereau extract.
Finance reconciles the amer1cargo claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| cargo ref | str | 10 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| created by | str | 12 |
| contact email | str | 80 |

Owner: Claims team.
