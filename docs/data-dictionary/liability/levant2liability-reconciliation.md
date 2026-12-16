# Levant2Liability Reconciliation

Finance reconciles the levant2liability reconciliation totals against the ledger at the end of each period.
The nightly batch picks up open levant2liability reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| liability ref | str | 16 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| line count | int | 5 |

Owner: Claims team.
