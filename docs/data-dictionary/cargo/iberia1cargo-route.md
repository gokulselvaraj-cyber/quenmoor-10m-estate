# Iberia1Cargo Route

Finance reconciles the iberia1cargo route totals against the ledger at the end of each period.
The nightly batch picks up open iberia1cargo route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| cargo ref | str | 10 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| peril code | code | 4 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| expiry date | date | 8 |

Owner: Reinsurance team.
