# Levant Reinsurance Reconciliation

Every change to a levant reinsurance reconciliation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant reinsurance reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| reinsurance ref | str | 16 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| remarks | str | 120 |
| country code | code | 2 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| settlement date | date | 8 |

Owner: Finance team.
