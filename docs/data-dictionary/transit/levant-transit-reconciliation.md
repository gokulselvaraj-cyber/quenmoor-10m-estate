# Levant Transit Reconciliation

Every change to a levant transit reconciliation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant transit reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| transit ref | str | 10 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| line count | int | 5 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| created by | str | 12 |

Owner: Underwriting team.
