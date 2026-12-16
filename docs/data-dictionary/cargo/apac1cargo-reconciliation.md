# Apac1Cargo Reconciliation

The nightly batch picks up open apac1cargo reconciliation records and carries them into the bordereau extract.
The apac1cargo reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| cargo ref | str | 12 |
| line count | int | 5 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| priority | int | 3 |
| tax amount | dec | 13 |
| container count | int | 5 |
| expiry date | date | 8 |
| remarks | str | 120 |
| contact email | str | 80 |
| created by | str | 12 |

Owner: Claims team.
