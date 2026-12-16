# Iberia1Fleet Hold

Finance reconciles the iberia1fleet hold totals against the ledger at the end of each period.
The nightly batch picks up open iberia1fleet hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| fleet ref | str | 10 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| effective date | date | 8 |
| broker ref | str | 14 |
| container count | int | 5 |
| cargo class | code | 4 |
| contact email | str | 80 |
| approved flag | bool | 1 |

Owner: Claims team.
