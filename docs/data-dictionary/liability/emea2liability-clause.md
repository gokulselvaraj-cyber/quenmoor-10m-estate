# Emea2Liability Clause

The emea2liability clause is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2liability clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| liability ref | str | 12 |
| expiry date | date | 8 |
| peril code | code | 4 |
| status code | code | 3 |
| line count | int | 5 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| priority | int | 3 |
| port of loading | str | 5 |
| treaty ref | str | 12 |

Owner: Claims team.
