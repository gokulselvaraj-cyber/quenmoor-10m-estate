# Amer1Liability Policy

Finance reconciles the amer1liability policy totals against the ledger at the end of each period.
The nightly batch picks up open amer1liability policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| liability ref | str | 12 |
| rate pct | dec | 7 |
| line count | int | 5 |
| peril code | code | 4 |
| effective date | date | 8 |
| contact email | str | 80 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| status code | code | 3 |

Owner: Underwriting team.
