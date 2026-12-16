# Iberia1Cargo Exclusion

The nightly batch picks up open iberia1cargo exclusion records and carries them into the bordereau extract.
The nightly batch picks up open iberia1cargo exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| cargo ref | str | 16 |
| gross amount | dec | 15 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
