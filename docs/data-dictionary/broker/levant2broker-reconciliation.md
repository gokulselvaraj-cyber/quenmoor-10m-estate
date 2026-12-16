# Levant2Broker Reconciliation

The nightly batch picks up open levant2broker reconciliation records and carries them into the bordereau extract.
Finance reconciles the levant2broker reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| broker ref | str | 10 |
| peril code | code | 4 |
| port of loading | str | 5 |
| country code | code | 2 |
| settlement date | date | 8 |
| created by | str | 12 |
| priority | int | 3 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| line count | int | 5 |
| container count | int | 5 |
| currency code | code | 3 |

Owner: Reinsurance team.
