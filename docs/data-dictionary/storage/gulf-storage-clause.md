# Gulf Storage Clause

The nightly batch picks up open gulf storage clause records and carries them into the bordereau extract.
Finance reconciles the gulf storage clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| storage ref | str | 12 |
| effective date | date | 8 |
| country code | code | 2 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| currency code | code | 3 |
| peril code | code | 4 |
| port of loading | str | 5 |
| line count | int | 5 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| vessel name | str | 40 |

Owner: Operations team.
