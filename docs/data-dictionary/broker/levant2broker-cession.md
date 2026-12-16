# Levant2Broker Cession

The nightly batch picks up open levant2broker cession records and carries them into the bordereau extract.
Finance reconciles the levant2broker cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| broker ref | str | 12 |
| vessel name | str | 40 |
| container count | int | 5 |
| rate pct | dec | 7 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| status code | code | 3 |
| voyage ref | str | 16 |
| line count | int | 5 |

Owner: Underwriting team.
