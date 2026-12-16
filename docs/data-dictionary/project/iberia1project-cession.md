# Iberia1Project Cession

The nightly batch picks up open iberia1project cession records and carries them into the bordereau extract.
Finance reconciles the iberia1project cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| project ref | str | 12 |
| created by | str | 12 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |

Owner: Reinsurance team.
