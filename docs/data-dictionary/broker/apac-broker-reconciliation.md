# Apac Broker Reconciliation

The nightly batch picks up open apac broker reconciliation records and carries them into the bordereau extract.
The apac broker reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| broker ref | str | 12 |
| line count | int | 5 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| container count | int | 5 |
| gross amount | dec | 15 |
| created by | str | 12 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| effective date | date | 8 |
| settlement date | date | 8 |

Owner: Finance team.
