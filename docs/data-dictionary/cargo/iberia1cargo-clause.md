# Iberia1Cargo Clause

Finance reconciles the iberia1cargo clause totals against the ledger at the end of each period.
The nightly batch picks up open iberia1cargo clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| cargo ref | str | 16 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| priority | int | 3 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| country code | code | 2 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
