# Project Policy

Finance reconciles the project policy totals against the ledger at the end of each period.
The nightly batch picks up open project policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| project ref | str | 10 |
| effective date | date | 8 |
| insured name | str | 60 |
| port of loading | str | 5 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |

Owner: Reinsurance team.
